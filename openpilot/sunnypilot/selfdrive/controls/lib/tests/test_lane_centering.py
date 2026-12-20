from openpilot.common.params import Params
from openpilot.sunnypilot.selfdrive.controls.lib.lane_centering import LaneCentering, get_lane_centering, migrate_lane_centering


def _fresh(blendful: bool, lane_guard: bool) -> Params:
  params = Params()
  params.remove("LaneCentering")
  params.put_bool("Blendful", blendful, block=True)
  params.put_bool("LaneGuardEnabled", lane_guard, block=True)
  return params


def test_old_toggles_carry_over():
  for blendful, lane_guard, expected in ((False, False, LaneCentering.off), (True, False, LaneCentering.blendful),
                                         (False, True, LaneCentering.lane_guard), (True, True, LaneCentering.lane_guard)):
    params = _fresh(blendful, lane_guard)
    migrate_lane_centering(params)
    assert get_lane_centering(params) == expected


def test_a_choice_already_made_is_kept():
  params = _fresh(False, True)
  params.put("LaneCentering", int(LaneCentering.blendful), block=True)
  migrate_lane_centering(params)
  assert get_lane_centering(params) == LaneCentering.blendful
