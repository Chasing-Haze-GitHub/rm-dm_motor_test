#ifndef CONTROL_HPP
#define CONTROL_HPP

#include "cmsis_os.h"
#include "motor/rm_motor/rm_motor.hpp"
#include "motor/dm_motor/dm_motor.hpp"
#include "motor/lk_motor/lk_motor.hpp"
#include "io/dbus/dbus.hpp"
#include "tools/pid/pid.hpp"
#include "motor_select.hpp"

#include "tools/math_tools/math_tools.hpp"
#include "tools/pid/pid.hpp"

#include "can/can.hpp"

constexpr float P_MAX = 3.141593f;
constexpr float V_MAX = 30.0f;
constexpr float T_MAX = 10.0f;

inline sp::DM_Motor dm_motor_4310(0x01, 0x11, P_MAX, V_MAX, T_MAX);

inline sp::RM_Motor rm_motor_3508(2, sp::RM_Motors::M3508);
inline sp::RM_Motor rm_motor_3508_second(3, sp::RM_Motors::M3508);

inline sp::RM_Motor rm_motor_6020(1, sp::RM_Motors::GM6020_V);
inline sp::RM_Motor rm_motor_2006(1, sp::RM_Motors::M2006);

// 电机使能
inline bool motor_enable_flag = false;	   // 电机使能标志
inline uint16_t motor_enable_counter = 0;  // 电机使能计数器
constexpr int MOTOR_ENABLE_PERIOD = 15000;
constexpr int MOTOR_ENABLE_TRIGGER = 5000;

extern sp::DBus remote;


//                    		 dt         kp      ki      kd     mo    mio   alpha  ang?  dynamic?
/// 摩擦轮单速度环
inline sp::PID Left_Fric_Speed_Pid(0.001, 0.0045f, 0.0f, 0.0f, 1.0f, 0.1f, 0.25f, false, true);
inline sp::PID Right_Fric_Speed_Pid(0.001, 0.0045f, 0.f, 0.0f, 1.0f, 0.1f, 0.25f, false, true);



#endif