#include "LIDAR.h"
// our array where we will store 1 rotation
static uint8_t storage[NUMOFBYTES];
//lidar_scan will return true if nothing is in front of robot
bool lidar_scan(XMC_USIC_CH_t* channel)
{
  
  // uint16_t XMC_UART_CH_GetReceivedData(XMC_USIC_CH_t *const channel);
  // //send stop
  // XMC_UART_CH_Transmit(channel, 0xA5);
  // XMC_UART_CH_Transmit(channel, 0x40);
  
  // XMC_UART_CH_Transmit(channel, 0xA5);
  // XMC_UART_CH_Transmit(channel, 0x52);
  // XMC_Delay(5);
  
  // printf("Output \r \n");
  // XMC_UART_CH_ClearStatusFlag(channel,XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED);
  // XMC_Delay(20);
  // XMC_UART_CH_Transmit(channel, 0xA5);
  // XMC_UART_CH_Transmit(channel, 0x52);
        
  // for(int i = 0; i < 10; i++)
  // {
  //   int while_counter =0;
  //   while(!(XMC_UART_CH_GetStatusFlag(channel) & XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED))
  //   {
  //     while_counter++;
  //     if(while_counter >100000)
  //     {
  //       Lidar_Stuck(channel);
  //       return false;
  //     }
  //   //wait until receive everything
  //   }
  //   XMC_UART_CH_ClearStatusFlag(channel,XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED);

  //   volatile uint16_t message = (uint16_t)(XMC_UART_CH_GetReceivedData(channel) & 0xFF);

  //   if(i == 0)
  //   {
  //     int first_counter = 0;
  //     while(message != 0xA5)
  //     {
  //       first_counter++;
  //       if(first_counter >100000)
  //       {
  //         Lidar_Stuck(channel);
  //         return false;
  //       }
  //       message = (uint16_t) (XMC_UART_CH_GetReceivedData	(	 channel	) & 0xFF) ;
  //     }
  //   }
  //   printf("%x \r" , message);
  // }
  // printf("\n\r");

  XMC_Delay(20);
  volatile uint8_t sample_byte = 0;
        //global
        // about 1400 measurements per scan and 5 bytes per measurement
        // const uint16_t NUMOFBYTES = 1450 * 5;
        // volatile uint8_t storage[NUMOFBYTES];
        //for verification all bytees written will insert FF to array
        // for(int i = 0; i < NUMOFBYTES; i++){
        //     storage[i] = 0xFF;
        // }
  //intilazizaton 7 bit message
  //XMC_UART_CH_ClearStatusFlag(channel,XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED);
  uint32_t flag = XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED | XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION | XMC_UART_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION;
  XMC_UART_CH_ClearStatusFlag(channel, flag);
  uint8_t info[7];
  XMC_Delay(20);
  XMC_UART_CH_Transmit(channel, 0xA5)	;
  XMC_UART_CH_Transmit(channel, 0x20)	;
  int while_counter = 0;
  for( int i = 0; i < 7; i ++)
  {
    while(!(XMC_UART_CH_GetStatusFlag(channel) & XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED))
    {
      //wait until receive everything
      while_counter++;
      if(while_counter >500000)
      {
        Lidar_Stuck(channel);
        return false;
      }
    }
    XMC_UART_CH_ClearStatusFlag(channel,XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED);
    info[i] = (uint16_t) (XMC_UART_CH_GetReceivedData	(	 channel	) & 0xFF) ;
    if( i ==0)
    {
      int first_counter = 0;
      while(info[0] != 0xA5)
      {
        first_counter++;
        if(first_counter >100000)
        {
          Lidar_Stuck(channel);
          char* message_fail = "Lidar Stuck Status\n";
          UART_Write(XBEE_UART_CH, (uint8_t*)message_fail, strlen(message_fail));
          return false;
        }
        info[0] = (uint16_t) (XMC_UART_CH_GetReceivedData	(	 channel	) & 0xFF) ;
      }
    }
    //printf("%x \r" , message);
  }
  //printf("\n");
  printf("New Info");
  for(int i = 0; i < 7; i++)
  {printf("%x " , info[i]);}
  printf("\n \r");

  for (int i = 0; i < NUMOFBYTES; i++)
  {
    int while_counter = 0;
    while( ! (XMC_UART_CH_GetStatusFlag(channel) & XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED))
    {
      while_counter++;
       if(while_counter >200000000){
           Lidar_Stuck(channel);
       char* message_fail = "Lidar Stuck Data\n";
       UART_Write(XBEE_UART_CH, (uint8_t*)message_fail, strlen(message_fail));
           return false;
       }
      //wait until receive everything

    }
    XMC_UART_CH_ClearStatusFlag(channel,XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED);
    //static cast throws way top 8 bits
    sample_byte = (uint8_t) (XMC_UART_CH_GetReceivedData(channel));
    storage[i] = sample_byte;
  }

  //send stop have to wait 1 ms
  XMC_UART_CH_Transmit	(	channel, 0xA5)	;
  XMC_UART_CH_Transmit	(	channel, 0x25)	;
  XMC_Delay(5);
  printf("Done \n \r");
  //Only print the entire storage array if we are trying to debug the lidar
#ifdef LIDAR_DEBUG
  for(int i = 0; i < NUMOFBYTES ; i ++)
  {
    if(i % 5 == 0){printf("\n \r i = %d " , i);}
    printf("%x  " , storage[i]);    
  }
  printf("end \n" );
#endif 
  uint8_t count_left = 0;
  uint8_t count_right = 0;
int x_loc = pixy_target_x_loc();

  for (int i = 0 ; i < (NUMOFBYTES / 5); i++)
  {
    uint8_t byte0 = storage[5 * i];
    uint8_t byte1 = storage[5 * i + 1];
    uint8_t byte2 = storage[5 * i + 2];
    uint8_t byte3 = storage[5 * i + 3];
    uint8_t byte4 = storage[5 * i + 4];
    uint8_t s_bit = byte0 & 0x01;
    uint8_t s_inv = (byte0 >> 1) & 0x01;
    float quality = (byte0 >> 2) & 0x3F;
    uint8_t c_bit = byte1 & 0x01;

    float angle_q6 = (byte2 << 7) | (byte1 >> 1);
    float angle_deg = angle_q6 / 64.0;

    float distance_q2 = (byte4 << 8) | byte3;
    float distance_mm = distance_q2 / 4.0;
    if ((c_bit == 1) &&  (s_bit != s_inv) &&  distance_mm > 0)
    {
      // if point angle is greater than 345 or less than 20 degrees then obj is in front of us
      bool object_in_front_angle = (angle_deg >= 345.0 ) || (angle_deg <=20.0);
      //valid distance is if lidar point is within 0.5 meters of front of lidar.
      bool super_close =  (distance_mm < 500.0);
      //if there is an object very close to us we will back up.

      if((object_in_front_angle) && (super_close)){
      int16_t speed_left= -80;
      int16_t speed_right = -80;
      for(int j = 0; j < 20; j ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
      }
        XMC_Delay(40);
       speed_left= 0;
       speed_right = 0;
      for(int j = 0; j < 20; j ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
      }
        return false;
      }
      //if there is an object 1m or closer then start the turning sequence. 
      bool close = (distance_mm < 1000.0);
      if(close){
        if(angle_deg >=345){
          count_left++;
        }
        else if(angle_deg<=20.0){
          count_right++;
        }
      }
      
    }  
  }
  // check if nothing is in front of us
  if((count_left + count_right) == 0)
  {
    return true;
  }
  else if(x_loc <157)
  {
    //if target is left of use and there is nothing front left then turn left.
    if(count_left == 0)
    {
      int16_t speed_left= -80;
      int16_t speed_right = 80;
      for(int i = 0; i < 20; i ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
      }
      XMC_Delay(40);
      
    }
    //if nothing is in right front then turn right
    else if(count_right == 0)
    {
      int16_t speed_left= 80;
      int16_t speed_right = -80;
      for(int i = 0; i < 20; i ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
        
      }
      XMC_Delay(40);
    }
    //turn left
    else
    {
      int16_t speed_left= -80;
      int16_t speed_right = 80;
      for(int i = 0; i < 20; i ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
        XMC_Delay(2);
      }
      XMC_Delay(40);
    }
  }
  // if target is to right side of robot
  // logic similar to if statements above.
  else
  {
    //turn right
    if(count_right == 0)
    {
      int16_t speed_left= 80;
      int16_t speed_right = -80;
      for(int i = 0; i < 20; i ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
        
      } 
      XMC_Delay(40);
    }
    //turn left 
    else if(count_left == 0)
    {
      int16_t speed_left= -80;
      int16_t speed_right = 80;
      for(int i = 0; i < 20; i ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
        
      }
      XMC_Delay(40);
    }
    //turn right
    else
    {
      int16_t speed_left= 80;
      int16_t speed_right = -80;
      for(int i = 0; i < 20; i ++)
      {
          increment_towards_speed_left(speed_left, 5);
          increment_towards_speed_right(speed_right, 5);
          
      }
      XMC_Delay(40);
    } 
  } // stop and do another scan
  int16_t speed_left= 0;
      int16_t speed_right = 0;
      for(int i = 0; i < 20; i ++)
      {
        increment_towards_speed_left(speed_left, 5);
        increment_towards_speed_right(speed_right, 5);
      }
  // return false because most recent lidar scan detected someone
  return false;
}


void Lidar_Stuck(XMC_USIC_CH_t* channel){
  //send stop have to wait 1 ms
  XMC_UART_CH_Transmit(channel, 0xA5);
  XMC_UART_CH_Transmit(channel, 0x25);
  XMC_Delay(5);
  return;
}