#ifndef LIDAR_H
#define LIDAR_H
// when this is on will print all bytes
//uncomment to print everything
//#define LIDAR_DEBUG

#include "xmc_uart.h"
#include "stdint.h"
#include "UART.h"
#include "cybsp.h"
#include "cy_utils.h"
#include <stdio.h>
#include <stdbool.h>
// 363 = 2000 / 5.5 
// 2000 samples per rotation and 5.5 Hz rotation frequency
// NUMOFBYTES is num of bytes transmitted for 1 full rotation.
#define NUMOFBYTES (365 * 5)


// Does a scan of the sourroundings and if there is a object in front will return true
// Note: Will probably remove all the printf lines in this function later
bool Lidar_Scan(XMC_USIC_CH_t* channel);


#endif