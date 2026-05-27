/*******************************************************************************
* File Name:   main.c
*
* Description: This is the source code for the Empty Application Example
*              for ModusToolbox.
*
* Related Document: See README.md
*
*
*******************************************************************************
 * (c) 2021-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 * This software, associated documentation and materials ("Software") is
 * owned by Infineon Technologies AG or one of its affiliates ("Infineon")
 * and is protected by and subject to worldwide patent protection, worldwide
 * copyright laws, and international treaty provisions. Therefore, you may use
 * this Software only as provided in the license agreement accompanying the
 * software package from which you obtained this Software. If no license
 * agreement applies, then any use, reproduction, modification, translation, or
 * compilation of this Software is prohibited without the express written
 * permission of Infineon.
 *
 * Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
 * IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
 * THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
 * SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
 * Infineon reserves the right to make changes to the Software without notice.
 * You are responsible for properly designing, programming, and testing the
 * functionality and safety of your intended application of the Software, as
 * well as complying with any legal requirements related to its use. Infineon
 * does not guarantee that the Software will be free from intrusion, data theft
 * or loss, or other breaches ("Security Breaches"), and Infineon shall have
 * no liability arising out of any Security Breaches. Unless otherwise
 * explicitly approved by Infineon, the Software may not be used in any
 * application where a failure of the Product or any consequences of the use
 * thereof can reasonably be expected to result in personal injury.
*******************************************************************************/

/*******************************************************************************
* Header Files
*******************************************************************************/
#include "cyhal.h"
#include "cybsp.h"
#include "cy_retarget_io.h"
#include "mtb_bmi270.h"

/******************************************************************************
* Macros
*******************************************************************************/
#define I2C_CLK_FREQ_HZ (1000000u)

/*******************************************************************************
* Global Variables
*******************************************************************************/
static cyhal_i2c_t i2c;
static mtb_bmi270_t imu;
static mtb_bmi270_data_t imu_data;

/*******************************************************************************
* Function Name: main
*******************************************************************************/
int main(void)
{
    /* Initialize the device and board peripherals */
    cybsp_init();

    /* Initialize retarget-io for printf */
    cy_retarget_io_init(CYBSP_DEBUG_UART_TX, CYBSP_DEBUG_UART_RX, CY_RETARGET_IO_BAUDRATE);

    /* I2C configuration */
    cyhal_i2c_cfg_t i2c_cfg = {
        .is_slave = false,
        .address = 0,
        .frequencyhal_hz = I2C_CLK_FREQ_HZ
    };

    /* Initialize I2C */
    cyhal_i2c_init(&i2c, CYBSP_I2C_SDA, CYBSP_I2C_SCL, NULL);
    cyhal_i2c_configure(&i2c, &i2c_cfg);

    /* Initialize BMI270 */
    mtb_bmi270_init_i2c(&imu, &i2c, MTB_BMI270_ADDRESS_DEFAULT);
    mtb_bmi270_config_default(&imu);

    printf("\x1b[2J\x1b[;H");
    printf("BMI270 IMU - Acceleration Readout\r\n");

    for (;;)
    {
        mtb_bmi270_read(&imu, &imu_data);

        printf("Accel: X=%6d  Y=%6d  Z=%6d\r\n",
               imu_data.sensor_data.acc.x,
               imu_data.sensor_data.acc.y,
               imu_data.sensor_data.acc.z);

        cyhal_system_delay_ms(100);
    }
}

/* [] END OF FILE */
