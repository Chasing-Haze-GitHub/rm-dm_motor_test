#include "cmsis_os.h"
#include "io/plotter/plotter.hpp"
#include "io/dbus/dbus.hpp"
#include "motor/rm_motor/rm_motor.hpp"
#include "motor/dm_motor/dm_motor.hpp"
#include "motor/lk_motor/lk_motor.hpp"
#include "tools/pid/pid.hpp"
#include "tools/low_pass_filter/low_pass_filter.hpp"
#include "main/control_task.hpp"


sp::Plotter plotter(&huart1);

extern sp::PID Speed_Pid;


sp::LowPassFilter speed(0.01);
extern "C" void plot_task()
{
  while (true) {
    // speed.update(rm_motor_.torque);

    plotter.plot(
      // 0
      // rm_motor_.speed,
      // speed.out,
      // rm_motor_.torque
      // rm_motor_.
      // 15.0f * sinf(osKernelSysTick() * 0.001)

      // dm_motor_4310.speed

      rm_motor_3508.torque,
      rm_motor_3508_second.torque

    );

    osDelay(5);
  }
}