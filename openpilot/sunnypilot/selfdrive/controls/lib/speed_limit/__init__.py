"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
LIMIT_ADAPT_ACC = -1.  # m/s^2 Ideal acceleration for the adapting (braking) phase when approaching speed limits.
LIMIT_MAX_MAP_DATA_AGE = 10.  # s Maximum time to hold to map data, then consider it invalid inside limits controllers.

# EVPilot: Speed Limit Follow waits this long before moving the set speed, so a click on the set speed can keep yours.
# A lower limit waits less: on the 12-10/12-11 drives 5 s left the truck over a lower limit too long.
FOLLOW_RAISE_WINDOW = 5.  # s
FOLLOW_DROP_WINDOW = 2.5  # s

# EVPilot: a lower map limit ahead is handed on early enough that the truck reaches it where it begins. Once handed on,
# Speed Limit Follow waits FOLLOW_DROP_WINDOW, then lowers the set speed, and the planner's cruise law slows to it at
# most LIMIT_APPROACH_DECEL (A_CRUISE_MIN, jerk limited).
LIMIT_APPROACH_DECEL = 0.5  # m/s^2
# s. Extra lead for the cruise law's jerk-limited ramp in and out and the actuator delay.
LIMIT_APPROACH_LAG = 1.0
# m. Aim this far short of where the map puts the change: map change points can be ~25 m off the real sign.
LIMIT_APPROACH_MARGIN = 25.


def approach_handon_distance(v_ego: float, v_target: float) -> float:
  """Distance ahead of a lower limit (driven at v_target, offset included) at which to hand it on. Simulated with the
  planner's cruise law and 0.3 s actuator delay: 35->25 to 75->55 mph reach the new speed 15-48 m before the change
  point, with 0 to 1 s of GPS lag."""
  brake = max(0., v_ego ** 2 - v_target ** 2) / (2. * LIMIT_APPROACH_DECEL)
  return v_ego * (FOLLOW_DROP_WINDOW + LIMIT_APPROACH_LAG) + brake + LIMIT_APPROACH_MARGIN

# Speed Limit Assist constants
PCM_LONG_REQUIRED_MAX_SET_SPEED = {
  True: (33.3333, 36.1111),  # km/h, (120, 130)
  False: (31.2928, 35.7632),  # mph, (70, 80)
}

CONFIRM_SPEED_THRESHOLD = {
  True: 80,   # km/h
  False: 50,  # mph
}
