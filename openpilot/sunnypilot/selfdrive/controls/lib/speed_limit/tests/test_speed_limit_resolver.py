"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import random
import time

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE, approach_handon_distance
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import OffsetType

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver, ALL_SOURCES
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy
from openpilot.common.test import OpenpilotTestCase

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source


def create_mock(properties, mocker):
  mock = mocker.MagicMock()
  for _property, value in properties.items():
    setattr(mock, _property, value)
  return mock


def setup_sm_mock(mocker):
  cruise_speed_limit = random.uniform(0, 120)
  live_map_data_limit = random.uniform(0, 120)

  car_state = create_mock({
    'gasPressed': False,
    'brakePressed': False,
    'standstill': False,
  }, mocker)
  car_state_sp = create_mock({
    'speedLimit': cruise_speed_limit,
  }, mocker)
  live_map_data = create_mock({
    'speedLimit': live_map_data_limit,
    'speedLimitValid': True,
    'speedLimitAhead': 0.,
    'speedLimitAheadValid': 0.,
    'speedLimitAheadDistance': 0.,
  }, mocker)
  gps_data = create_mock({
    'unixTimestampMillis': time.monotonic() * 1e3,
  }, mocker)
  sm_mock = mocker.MagicMock()
  # the fix's age comes from when the SubMaster received it, on the monotonic clock
  sm_mock.recv_time = {'gpsLocation': time.monotonic(), 'gpsLocationExternal': time.monotonic()}
  sm_mock.__getitem__.side_effect = lambda key: {
    'carState': car_state,
    'liveMapDataSP': live_map_data,
    'carStateSP': car_state_sp,
    'gpsLocation': gps_data,
  }[key]
  return sm_mock


parametrized_policies = parameterized.expand(
  [
    (Policy.car_state_only, 'carStateSP', SpeedLimitSource.car),
    (Policy.car_state_priority, 'carStateSP', SpeedLimitSource.car),
    (Policy.map_data_only, 'liveMapDataSP', SpeedLimitSource.map),
    (Policy.map_data_priority, 'liveMapDataSP', SpeedLimitSource.map),
  ],
  names=["policy", "sm_key", "function_key"]
)


def resolver_class():
  return SpeedLimitResolver


class TestSpeedLimitResolverValidation(OpenpilotTestCase):

  @parameterized.expand(list(Policy), names=["policy"])
  def test_initial_state(self, resolver_class, policy):
    resolver = resolver_class()
    resolver.policy = policy
    for source in ALL_SOURCES:
      if source in resolver.limit_solutions:
        assert resolver.limit_solutions[source] == 0.
        assert resolver.distance_solutions[source] == 0.

  @parametrized_policies
  def test_resolver(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the resolver
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.speed_limit == source_speed_limit
    assert resolver.source == ALL_SOURCES[function_key]

  def test_resolver_combined(self, resolver_class, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.combined
    sm_mock = setup_sm_mock(mocker)
    socket_to_source = {'carStateSP': SpeedLimitSource.car, 'liveMapDataSP': SpeedLimitSource.map}
    minimum_key, minimum_speed_limit = min(
      ((key, sm_mock[key].speedLimit) for key in
       socket_to_source.keys()), key=lambda x: x[1])

    # Assert the resolver
    resolver.update(minimum_speed_limit, sm_mock)
    assert resolver.speed_limit == minimum_speed_limit
    assert resolver.source == socket_to_source[minimum_key]

  @parametrized_policies
  def test_parser(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the parsing
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.limit_solutions[ALL_SOURCES[function_key]] == source_speed_limit
    assert resolver.distance_solutions[ALL_SOURCES[function_key]] == 0.

  @parameterized.expand(list(Policy), names=["policy"])
  def test_resolve_interaction_in_update(self, resolver_class, policy, mocker):
    v_ego = 50
    resolver = resolver_class()
    resolver.policy = policy

    sm_mock = setup_sm_mock(mocker)
    resolver.update(v_ego, sm_mock)

    # After resolution
    assert resolver.speed_limit is not None
    assert resolver.distance is not None
    assert resolver.source is not None

  @parameterized.expand(list(Policy), names=["policy"])
  def test_old_map_data_ignored(self, resolver_class, policy, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = mocker.MagicMock()
    old = time.monotonic() - 2 * LIMIT_MAX_MAP_DATA_AGE
    sm_mock.recv_time = {'gpsLocation': old, 'gpsLocationExternal': old}
    resolver._get_from_map_data(sm_mock)
    assert resolver.limit_solutions[SpeedLimitSource.map] == 0.
    assert resolver.distance_solutions[SpeedLimitSource.map] == 0.


MPH = CV.MPH_TO_MS


class TestSpeedLimitAhead(OpenpilotTestCase):
  """EVPilot: a lower map limit ahead is handed on early enough to reach it where it begins, and stays handed on."""

  def _setup(self, mocker, limit, ahead, distance, fix_age=0.):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.offset_type = OffsetType.off
    map_data = create_mock({'speedLimit': limit * MPH, 'speedLimitValid': limit > 0, 'speedLimitAhead': ahead * MPH,
                            'speedLimitAheadValid': ahead > 0, 'speedLimitAheadDistance': distance}, mocker)
    sm = mocker.MagicMock()
    t = time.monotonic() - fix_age
    sm.recv_time = {'gpsLocation': t, 'gpsLocationExternal': t}
    sm.__getitem__.side_effect = lambda key: {'liveMapDataSP': map_data,
                                              'carStateSP': create_mock({'speedLimit': 0.}, mocker)}.get(key, mocker.MagicMock())
    return resolver, sm, map_data

  def test_far_away_keeps_the_current_limit(self, mocker):
    d = approach_handon_distance(55 * MPH, 35 * MPH)
    resolver, sm, _ = self._setup(mocker, 55, 35, d + 50)
    resolver.update(55 * MPH, sm)
    assert round(resolver.speed_limit / MPH) == 55 and resolver.distance == 0.

  def test_handed_on_in_time_and_kept_while_slowing(self, mocker):
    d = approach_handon_distance(55 * MPH, 35 * MPH)
    resolver, sm, map_data = self._setup(mocker, 55, 35, d - 5)
    resolver.update(55 * MPH, sm)
    assert round(resolver.speed_limit / MPH) == 35 and 0 < resolver.distance < d
    # slowing down shrinks the hand-on distance, but the limit ahead stays handed on
    map_data.speedLimitAheadDistance = d - 5
    resolver.update(40 * MPH, sm)
    assert round(resolver.speed_limit / MPH) == 35
    # a different limit ahead starts over
    map_data.speedLimitAhead = 45 * MPH
    resolver.update(40 * MPH, sm)
    assert round(resolver.speed_limit / MPH) == 55

  def test_offset_moves_the_hand_on_point(self, mocker):
    d_plain = approach_handon_distance(55 * MPH, 35 * MPH)
    d_offset = approach_handon_distance(55 * MPH, 40 * MPH)
    assert d_offset < d_plain
    resolver, sm, _ = self._setup(mocker, 55, 35, (d_plain + d_offset) / 2)
    resolver.offset_type = OffsetType.fixed
    resolver.offset_value = 5
    resolver.is_metric = False
    resolver.update(55 * MPH, sm)
    assert round(resolver.speed_limit / MPH) == 55  # with +5 the truck aims for 40, so it doesn't need to start yet

  def test_distance_travelled_since_the_fix_counts(self, mocker):
    d = approach_handon_distance(55 * MPH, 35 * MPH)
    resolver, sm, _ = self._setup(mocker, 55, 35, d + 20, fix_age=1.)  # 1 s old fix: ~25 m closer than mapd says
    resolver.update(55 * MPH, sm)
    assert round(resolver.speed_limit / MPH) == 35

  def test_higher_limit_ahead_waits_for_the_sign(self, mocker):
    resolver, sm, _ = self._setup(mocker, 35, 55, 10.)
    resolver.update(35 * MPH, sm)
    assert round(resolver.speed_limit / MPH) == 35
