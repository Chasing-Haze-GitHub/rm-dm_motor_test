#include "can.hpp"

void can1_recv(uint32_t stamp_ms)
{
	can1.recv();
	if (can1.rx_id ==dm_motor_4310.rx_id)
		dm_motor_4310.read(can1.rx_data, stamp_ms);

	if (can1.rx_id ==rm_motor_6020.rx_id)
		rm_motor_6020.read(can1.rx_data, stamp_ms);

	if (can1.rx_id ==rm_motor_3508.rx_id)
		rm_motor_3508.read(can1.rx_data, stamp_ms);

	if (can1.rx_id ==rm_motor_3508_second.rx_id)
		rm_motor_3508_second.read(can1.rx_data, stamp_ms);

	if (can1.rx_id ==rm_motor_2006.rx_id)
		rm_motor_2006.read(can1.rx_data, stamp_ms);

}

void can2_recv(uint32_t stamp_ms)
{
  can2.recv();
}

//can回调函数
extern "C" void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef * hcan)
{
	auto stamp_ms = osKernelSysTick();

	while (HAL_CAN_GetRxFifoFillLevel(hcan, CAN_RX_FIFO0) > 0) {

		if (hcan == &hcan1) {
    		can1_recv(stamp_ms);
		}

		if (hcan == &hcan2) {
      		can2_recv(stamp_ms);
		}
	}
}