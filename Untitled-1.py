from vex import *

brain = Brain()
controller = Controller()

# Left side motors
left_front = Motor(Ports.PORT1, GearSetting.RATIO_18_1, False)
left_back = Motor(Ports.PORT2, GearSetting.RATIO_18_1, False)

# Right side motors (reversed)
right_front = Motor(Ports.PORT9, GearSetting.RATIO_18_1, True)
right_back = Motor(Ports.PORT10, GearSetting.RATIO_18_1, True)

DEADZONE = 5
MAX_POWER = 100   # Change to 70 if too fast

while True:
    forward = controller.axis3.position()
    turn = controller.axis1.position()

    # Deadzone to stop drifting
    if abs(forward) < DEADZONE:
        forward = 0
    if abs(turn) < DEADZONE:
        turn = 0

    left_speed = (forward + turn) * (MAX_POWER / 100)
    right_speed = (forward - turn) * (MAX_POWER / 100)

    left_front.spin(FORWARD, left_speed, PERCENT)
    left_back.spin(FORWARD, left_speed, PERCENT)

    right_front.spin(FORWARD, right_speed, PERCENT)
    right_back.spin(FORWARD, right_speed, PERCENT)

    wait(20, MSEC)