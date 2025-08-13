#include "init.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>



void sampleAnim(int arrIn[SIZE][SIZE]) {
  int counter=0;
  for (int i=0; i<SIZE; i++)
  {
    int t=i%2;
    switch (t){
    case 0:
      for (int j=0; j<SIZE; j++) 
      {
        arrIn[i][j]=1;
        counter++;
        Save(0, counter, arrIn);        
      }
      break;
    case 1 :
      for (int k=SIZE-1; k>=0; k--)
      {
        arrIn[i][k]=1;
        counter++;
        Save(0, counter, arrIn);
      }
      break;
    }
  }

}

void spiral(int arrIn[][SIZE])
{
    int b, x = 0, y = 1;
    int m = 8;
    int n = 8;
    int count = 0;
    int dims = SIZE*SIZE;
    while (count < dims)
    {
        for (b = x; b < m; b++)
        {
                arrIn[x][b] = 1;
                count++;
                Save(1, count, arrIn);
        }
        for (b = y; b < n; b++)
        {
                arrIn[b][n - 1] = 1;
                count++;
                Save(1, count, arrIn);
        }
        y++;  n--;
        for (b = n - 1; b > x; b--)
        {
                arrIn[m - 1][b] = 1;
                count++;
                Save(1, count, arrIn);
        }
        for (b = m - 1; b > x; b--)
        {
                arrIn[b][x] = 1;
                count++;
                Save(1, count, arrIn);
        }
        x++; m--;
    }
}

void Save(int index, int count, int arrIn[][SIZE])
{
  struct anima animation = frames[index];
  animation.curFrame = count;
  animation.totalFrame++;
  for (int m=0; m<SIZE; m++)
  {
    for(int n=0; n<SIZE; n++)
    {
      animation.vis[count][m][n] = arrIn[m][n];
    }
  }
  frames[index] = animation;
}

void arr2Zero(int arr2In[][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      arr2In[i][j] = 0;
    }
  }
}

void printArr (int arr2In[][SIZE])
{ 
  for(int i = 0; i < SIZE ; i++)
  {
    for(int j = 0; j < SIZE ; j++)
    {printf("%d\t", arr2In[i][j]);}
    printf("\n");
  }
  printf("\n");
}

void playAnim(struct anima animation)
{
  for(int i=0; i<=animation.totalFrame; i++)
  {
    for (int j=0; j<SIZE; j++)
    {
      for(int k=0; k<SIZE; k++)
      {
        printf("%d\t", animation.vis[i][j][k]);
      }
      printf("\n");  
    }
    usleep(150000);
    if(i != animation.totalFrame){system("clear");}
  }
}


//THIS FUNCTION CONVERTS AN ANIMATION!
void convertAnima(struct anima animation, unsigned char data[])
{
  int temp[SIZE][SIZE];
  for(int i=0; i<=animation.totalFrame; i++)
  {
    for (int j=0; j<SIZE; j++)
    {
      for(int k=0; k<SIZE; k++)
      {
        temp[j][k] = animation.vis[i][j][k];
        //printf("%d\t", animation.vis[i][j][k]);
        //printf("%d\t", temp[j][k]);
      } 
      //printf("\n");
    }
    //usleep(100000);
    //printf("NEW FRAME!\n");
    convertFrame(temp, &data[0]);
  }  
  dataCount = 0;
}


//THIS FUNCTION CONVERTS EACH FRAME TO A SERIES
//OF DECIMAL VALUES TO BE READ IN BY THE LED
void convertFrame(int frameIn[SIZE][SIZE], unsigned char data[])
{
  for(int i=0; i<8; i++)
  {
    int con=0; 
    int count=7;
    for(int j=0; j<8; j++)
    {
      con += frameIn[i][j] * (int)pow(2, count);
      count--;
    }
    data[dataCount] = con;
    //printf("Data value at position %d is %d\n", dataCount, con);
    //printf("Specifically referencing the array: %d\n", data[dataCount]);
    dataCount++;
  }
  //printf("\n");
}
