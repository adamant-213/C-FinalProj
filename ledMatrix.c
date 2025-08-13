/*
* File name   : ledMatrix.c
* Description : display 0,1,Adeept
* Website     : www.adeept.com
* E-mail      : support@adeept.com
* Orig Author : Jason
* Orig Pub    : 2015/06/03
* Author	  : Adam Berndt
* Modified	  : 2022/12/10
* Description : Modified to allow for animation processing
*/
#include <wiringPi.h>
#include <stdio.h>
#include <unistd.h>
#include "back.c"

#define   RCLK  0   //memory clock input(STCP)
#define   SRCLK 1   //shift register clock input(SHCP)
#define   SDI   2   //serial data input
#define   DELAY 500 //PAUSE ON FRAME DELAY
#define ButtonPin 25 //Button

const unsigned char tab[] = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};
const unsigned char clear[] = {0, 0, 0, 0, 0, 0, 0, 0};

void init(void)
{
	pinMode(SDI, OUTPUT);
	pinMode(RCLK, OUTPUT);
	pinMode(SRCLK, OUTPUT);

	digitalWrite(SDI, 0);
	digitalWrite(RCLK, 0);
	digitalWrite(SRCLK, 0);
}

void hc595_in(unsigned char dat)
{
	int i;

	for(i=0;i<8;i++){
		digitalWrite(SDI, 0x80 & (dat<<i));
		digitalWrite(SRCLK, 1);
//		delay(1);
		digitalWrite(SRCLK, 0);
	}
}

void hc595_out()
{
	digitalWrite(RCLK, 1);
//	delay(1);
	digitalWrite(RCLK, 0);
}

int status=1;

int main(void)
{
 int i, j, k, m, n, p;
 if(wiringPiSetup() == -1)
 {
	printf("setup wiringPi failed !\n");
	return -1; 
 }
 init();
 pinMode(ButtonPin, INPUT);
 pullUpDnControl(ButtonPin, PUD_UP);
 int arrIn[SIZE][SIZE];

//3 Available animations, adjust comment blocks to view

/*
unsigned char data[] = 
	{
                0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, //NULL
                0,124,66,66,124,64,64,0, //P
                0,66,66,66,66,66,60,0, //U
                0,124,66, 66, 126,68,66,0, //R
                0,124,66,66,66,66,124,0, //D
                0,66,66,66,66,66,60,0, //U
                0,126,64,64,126,64,126,0x00, //E
                60,66,165,129,195,189,66,60, //:)
                0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00  //NULL
        };
*/


 arr2Zero(arrIn);
 sampleAnim(arrIn);
 struct anima animation0 = frames[0];
 arr2Zero(arrIn);
 spiral(arrIn);
 struct anima animation1 = frames[1];

// unsigned char data[animation0.totalFrame * SIZE];
// convertAnima(animation0, &data[0]);

 unsigned char data[animation1.totalFrame * SIZE];
 convertAnima(animation1, &data[0]);

 int t=0;
	while(1){
		//Button loop
		if(digitalRead(ButtonPin) == 0)
		{
			delay(1);
			if(digitalRead(ButtonPin) == 0)
			{
				status=!status;
				t=!t;
				printf("Playing\n");
			}
			else(t=0);
		while(!digitalRead(ButtonPin));
		}
		delay(1);
	//Animation loop
	if(t==1)
	{
		for(i=0; i<sizeof(data)-8; i++){
			for(k=0; k<15; k++){
				for(j=0; j<8; j++){
					//Loads in 1 row at a time
					//From the bottom of the matrix
					hc595_in(data[i+j]);
					hc595_in(tab[j]);
					hc595_out();
					usleep(1);
				}
				for(p=0; p<16; p++)
				{
				//Pause on current frame
				//Every 8th of i is a full frame
				//Adjust usleep for longer pause
				//Longer pauses result in more flickering!
				//Best to keep between 500 and 1000
				if(i%8==0){hc595_out();usleep(DELAY);}
				}
			}
			//Empty space between frames
			//Adjust usleep timer for longer pause
			if(i%8==0){
			for(n=0; n<15; n++){
				for(m=0; m<8; m++){
					hc595_in(clear[m]);
					hc595_out();
					usleep(1);
				}
			}}
		}
	printf("Done!\n");
	}t=0;
	//Fixes bug w/ first row lit at end
	hc595_in(clear[0]);hc595_out();usleep(1);
	}
	return 0;
}
