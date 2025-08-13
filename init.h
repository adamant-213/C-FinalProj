#define SIZE 8
#define MAXFRAME  512

struct anima
{
  int curFrame;
  int totalFrame;
  int vis[MAXFRAME][SIZE][SIZE];
};
struct anima frames[10];
int animations = 0;
int dataCount = 0;

void arr2Zero(int arr2In[][SIZE]);
void printArr(int [][SIZE]);
void sampleAnim(int arrIn[SIZE][SIZE]);
void spiral(int arrIn[][SIZE]);
void Save(int index, int count, int arrIn[][SIZE]);
void playAnim(struct anima animation);
void convertFrame(int [SIZE][SIZE], unsigned char []);
void convertAnima(struct anima animation, unsigned char []);

