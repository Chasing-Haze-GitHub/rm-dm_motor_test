#include "control_task.hpp"



#ifdef DM_MOTOR_4310

extern "C" void control_task()
{
    can1.config();
	can1.start();
	can2.config();
	can2.start();

    while (true) {

        if (motor_enable_counter == MOTOR_ENABLE_TRIGGER) motor_enable_flag = true;
		motor_enable_counter = (motor_enable_counter + 1) % MOTOR_ENABLE_PERIOD;

		if (motor_enable_flag) {

            dm_motor_4310.write_clear_error(can1.tx_data);
            can1.send(dm_motor_4310.tx_id);
            dm_motor_4310.write_enable(can1.tx_data);
            can1.send(dm_motor_4310.tx_id);

			motor_enable_flag = false;
			continue;
		}

        if (remote.sw_r == sp::DBusSwitchMode::MID) {
            dm_motor_4310.cmd(0.3f);
        }
        else {
            dm_motor_4310.cmd(0.0f);
        }

        dm_motor_4310.write(can1.tx_data);
        can1.send(dm_motor_4310.tx_id);


        osDelay(1);
    }
}


#endif



#ifdef RM_MOTOR_3508

extern "C" void control_task()
{
    can1.config();
	can1.start();
	can2.config();
	can2.start();

    while (true) {


        if (remote.sw_r == sp::DBusSwitchMode::MID) {
            Left_Fric_Speed_Pid.calc(660, rm_motor_3508.speed);
            Right_Fric_Speed_Pid.calc(660, rm_motor_3508_second.speed);

            rm_motor_3508.cmd(Left_Fric_Speed_Pid.out);
            rm_motor_3508_second.cmd(Right_Fric_Speed_Pid.out);


        }
        else {

            Left_Fric_Speed_Pid.calc(0, rm_motor_3508.speed);
            Right_Fric_Speed_Pid.calc(0, rm_motor_3508_second.speed);

            rm_motor_3508.cmd(Left_Fric_Speed_Pid.out);
            rm_motor_3508_second.cmd(Right_Fric_Speed_Pid.out);



            // rm_motor_3508.cmd(0.0f);
            // rm_motor_3508_second.cmd(0.0f);
        }

        rm_motor_3508.write(can1.tx_data);
        rm_motor_3508_second.write(can1.tx_data);
        can1.send(rm_motor_3508.tx_id);


        osDelay(1);
    }
}


#endif



#ifdef RM_MOTOR_6020

extern "C" void control_task()
{
    can1.config();
	can1.start();
	can2.config();
	can2.start();

    while (true) {


        if (remote.sw_r == sp::DBusSwitchMode::MID) {
            rm_motor_6020.cmd(3.0f);
        }
        else {
            rm_motor_6020.cmd(0.0f);
        }

        rm_motor_6020.write(can1.tx_data);
        can1.send(rm_motor_6020.tx_id);


        osDelay(1);
    }
}


#endif




// sp::PID Speed_Pid(0.001f, 0.5f, 0.5f, 0.0f, 3.0f, 2.0f, 0.5f, false, true);


// extern "C" void control_task()
// {
//     can1.config();
// 	can1.start();
// 	can2.config();
// 	can2.start();

//     while (true) {

//         if (motor_enable_counter == MOTOR_ENABLE_TRIGGER) motor_enable_flag = true;
// 		motor_enable_counter = (motor_enable_counter + 1) % MOTOR_ENABLE_PERIOD;

// 		if (motor_enable_flag) {
//             if (dm_motor_.error != 1 && dm_motor_.error != 0) {
//                 dm_motor_.write_clear_error(can1.tx_data);
//                 can1.send(dm_motor_.tx_id);
//                 dm_motor_.write_enable(can1.tx_data);
//                 can1.send(dm_motor_.tx_id);
//             }

//             if (!dm_motor_.error || !dm_motor_.is_alive(osKernelSysTick())) {
//                 dm_motor_.write_enable(can1.tx_data);
//                 can1.send(dm_motor_.tx_id);
//             }
// 			motor_enable_flag = false;
// 			continue;
// 		}

//         if (remote.sw_r == sp::DBusSwitchMode::MID) {
//             // Speed_Pid.calc(15.0f * sinf(osKernelSysTick() * 0.005), rm_motor_.speed);
//             // Speed_Pid.calc(-15.0f, rm_motor_.speed);
//             // rm_motor_.cmd(Speed_Pid.out);
//             // rm_motor_.cmd(10.0f); //6020
//             // rm_motor_.cmd(0.003f); //2006
//         }
//         else {
//             // rm_motor_.cmd(0.0f);
//         }

//         // rm_motor_.write(can1.tx_data);
//         // can1.send(rm_motor_.tx_id);


//         osDelay(1);
//     }
// }