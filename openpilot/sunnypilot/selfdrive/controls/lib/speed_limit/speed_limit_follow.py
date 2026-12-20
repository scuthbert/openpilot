"""
EVPilot: Speed Limit Follow (Rivian, openpilot longitudinal).

When the speed limit changes (the resolver's limit plus offset, so the Speed Limit Policy decides the sources), chime and
wait FOLLOW_DROP_WINDOW (lower) or FOLLOW_RAISE_WINDOW (higher) seconds, then move the set speed to it. Like
sunnypilot's Speed Limit Assist, a raise below CONFIRM_SPEED_THRESHOLD (50 mph / 80 km/h, for the set speed or the new
limit) needs the driver's OK: a + click within the window takes it, and with no click it is ignored. Drops, and raises
with both at or above the threshold, apply on their own. A lower map limit
ahead is handed on by the resolver early enough to reach it where it begins. Any set-speed change in that window (a click on the right
steering wheel button) denies it: the set speed stays where the driver put it, and that limit is left alone until a
different one comes along.

sunnypilot's Speed Limit Assist asks the driver to confirm with cruise + / - button events, which the Rivian port doesn't
have (openpilot keeps the Rivian set speed itself, in CarStateExt), so on the Rivian Speed Limit Mode "Assist" runs this
instead.
"""
from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import CONFIRM_SPEED_THRESHOLD, FOLLOW_DROP_WINDOW, \
  FOLLOW_RAISE_WINDOW
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP

FollowState = custom.LongitudinalPlanSP.SpeedLimit.FollowState
EventNameSP = custom.OnroadEventSP.EventName



class SpeedLimitFollow:
  def __init__(self):
    self.state = FollowState.off
    self.target = 0.      # m/s, pending or last applied set speed
    self.keep = 0.        # m/s, the set speed when the change came up
    self.counter = 0      # +1 per applied change, the car port acts on a new value
    self.timer = 0.
    self.handled = 0      # cluster-unit limit last applied or denied: not offered again until the limit changes
    self.confirm = False  # the pending change is a raise that needs a + click (else it's ignored)

  def update(self, enabled: bool, long_enabled: bool, v_cruise: float, speed_limit: float, is_metric: bool,
             events_sp: EventsSP) -> None:
    """v_cruise: the current set speed, m/s. speed_limit: the limit plus offset, m/s, 0 for none."""
    if not enabled:
      self.state = FollowState.off
      self.timer = 0.
      return
    if self.state == FollowState.off:
      self.state = FollowState.idle

    conv = CV.MS_TO_KPH if is_metric else CV.MS_TO_MPH
    target = round(speed_limit * conv)
    current = round(v_cruise * conv)

    if not long_enabled or target <= 0:
      self.state = FollowState.idle
      self.timer = 0.
      return

    if self.state == FollowState.pending:
      keep = round(self.keep * conv)
      if current != keep:
        self.handled = round(self.target * conv)
        self.state = FollowState.idle
        if self.confirm and current > keep:
          self.counter += 1  # + click on a raise that asked for one: take it
        # otherwise the driver changed the set speed in the window: keep theirs, and leave this limit alone
      elif target != round(self.target * conv):
        self._start(target, current, conv, v_cruise, is_metric, events_sp)  # a different limit during the window
      elif target == current:
        self.handled = target
        self.state = FollowState.idle
      else:
        self.timer = max(0., self.timer - DT_MDL)
        events_sp.add(EventNameSP.speedLimitFollowPending)
        if self.timer <= 0.:
          if not self.confirm:
            self.counter += 1  # a raise that needed a click and got none is ignored
          self.handled = target
          self.state = FollowState.idle
      return

    if target != self.handled:
      if target == current:
        self.handled = target
      else:
        self._start(target, current, conv, v_cruise, is_metric, events_sp)

  def _start(self, target: int, current: int, conv: float, v_cruise: float, is_metric: bool, events_sp: EventsSP) -> None:
    threshold = CONFIRM_SPEED_THRESHOLD[is_metric]
    self.state = FollowState.pending
    self.target = target / conv
    self.keep = v_cruise
    self.confirm = target > current and not (current >= threshold and target >= threshold)
    self.timer = FOLLOW_DROP_WINDOW if target < current else FOLLOW_RAISE_WINDOW
    events_sp.add(EventNameSP.speedLimitFollowPending)
