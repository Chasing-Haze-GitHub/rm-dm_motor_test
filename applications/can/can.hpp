#ifndef CAN_HPP
#define CAN_HPP

#include "can.h"
#include "cmsis_os.h"
#include "io/can/can.hpp"
#include "main/control_task.hpp"

#include "motor/rm_motor/rm_motor.hpp"
#include "motor/dm_motor/dm_motor.hpp"
#include "motor/lk_motor/lk_motor.hpp"

inline sp::CAN can1(&hcan1);
inline sp::CAN can2(&hcan2);

#endif  // CAN_HPP