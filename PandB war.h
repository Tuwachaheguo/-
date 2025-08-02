#pragma once
#include<stdio.h>
#include<easyx.h>
#include<stdlib.h>
#include<stdbool.h>
#include<time.h>
#include<math.h>
#include"tools.h"
#include"vector2.h"

#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")
#define WIGHT 1000
#define HEIGHT 600
#define WIGHT_PLANT 81//种植的植物列的宽度
#define HEIGHT_PLANT 102//种植的植物行的高度
#define BASE_WIGHT 256//植物的起始基准坐标x
#define BASE_HEIGHT 179//植物的起始基准坐标y
enum
{
	Card_ONE,
	Card_TWO,
	Cards_COUNT
};
enum
{
	SUNSHINE_DOWN,
    SUNSHINE_GROUND,
	SUNSHINE_COLLECT,
	SUNSHINE_RPODUCT
};
typedef struct Plant {
	int type;
	int frameIndex;
	bool catched;
	int deadTime;
	int x, y;
	int timer;
	bool flag;//判断这个位置上是否有僵尸
};
struct Plant map[3][9];
struct sunshineBall
{
	int x;
	int y;
	int frameindex;//当前图片帧的序列号
	int destY;//阳光飘落的目标位置
	bool mark;
	int timecount;

	float xoff;
	float yoff;

	float t;//贝塞尔曲线的时间点
	vector2 p1,p2,p3,p4;
	vector2 pCur;
	float speed;
	int statut;
};
struct sunshineBall balls[20];
struct zm
{
	int x;
	int y;
	int frameindex;
	bool mark;
	int speed;
	int row;
	int blood;
	bool dead;
	bool eating;
};
int Curzmx;
int Curzmy;
struct zm zms[10];
IMAGE imgZMdead[20];
IMAGE imgZMEat[21];
IMAGE imgZmstand[11];
struct bullet
{
	int x, y;
	int row;
	bool mark;
	int speed;
	bool blast;
	int frameindex;
};
struct bullet Bullets[30];
IMAGE imgBallblast[4];
IMAGE imgbulltNum;
IMAGE imgZM[22];
IMAGE imgSunshineBall[29];
IMAGE img_bk;//背景图片
IMAGE img_bar;//植物卡片格子
IMAGE img_cards[Cards_COUNT];//植物卡片
IMAGE* img_plants[Cards_COUNT][20];
int curX, curY;//当前选中的植物在移动过程中的位置变量
int curplant;
int sunshine;
int bcount = sizeof(Bullets) / sizeof(Bullets[0]);
int zcount = sizeof(zms) / sizeof(zms[0]);
//函数声明区
void gameIint();
void updateWindow();
void uerClick();
bool fileExist(const char* name);
void updateplant();
void startUI();
void createSunshine();
void updateSunshine();
void viewScence();
//函数定义区
void viewScence()
{
	int xMin = WIGHT - img_bk.getwidth();
	for (int x = 0; x >= xMin; x -= 2)
	{
		BeginBatchDraw();
		putimage(x, 0, &img_bk);

		EndBatchDraw();
		Sleep(10);
	}
}
bool fileExist(const char* name)
{
	FILE* fp = fopen(name, "r");
	if (fp)
	{
		fclose(fp);
	}
	return fp != NULL;
}
void gameIint()
{
	
	loadimage(&img_bk, "res/bg.jpg");
	loadimage(&img_bar, "res/bar5.png");
	//初始化卡牌
	memset(img_plants, 0, sizeof(img_plants));
	memset(map, 0, sizeof(map));
	char name[64];
	for(int i=0;i< Cards_COUNT;i++)
	{
		sprintf_s(name, sizeof(name), "res/Cards/card_%d.png", i + 1);
		loadimage(&img_cards[i], name);
		for (int j = 0; j < 20; j++)
		{
			sprintf_s(name, sizeof(name), "res/zhiwu/%d/%d.png", i, j + 1);
			if(fileExist(name))
			{
				img_plants[i][j] = new IMAGE;
				loadimage(img_plants[i][j], name);
			}
			else
			{
				break;
			}
		}
	}
	curplant = 0;
	sunshine = 100;
	memset(balls, 0, sizeof(balls));//初始化balls数组
	for (int i = 0; i < 29; i++)
	{
		sprintf_s(name, sizeof(name), "res/sunshine/%d.png",i+1);
		loadimage(&imgSunshineBall[i], name);
	}
	srand(time(NULL));
	initgraph(WIGHT,HEIGHT,1);
	LOGFONT f;
	gettextstyle(&f);
	f.lfHeight = 30;
	f.lfWeight = 15;
	strcpy(f.lfFaceName, "Segoe UI Black");
	f.lfQuality = ANTIALIASED_QUALITY;//文字抗锯齿效果
	settextstyle(&f);
	setbkmode(TRANSPARENT);
	settextcolor(BLACK);
	//初始化僵尸
	memset(zms, 0, sizeof(zms));
	for (int i = 0; i < 22; i++)
	{
		sprintf_s(name, sizeof(name), "res/zm/%d.png", i + 1);
		loadimage(&imgZM[i], name);
	}
	loadimage(&imgbulltNum, "res/bullets/bullet_normal.png");
	memset(Bullets, 0, sizeof(Bullets));
	loadimage(&imgBallblast[3], "res/bullets/bullet_blast.png");
	for (int i = 0; i < 3; i++)
	{
		float k = (i + 1) * 0.2;
		loadimage(&imgBallblast[i], "res/bullets/bullet_blast.png",
			imgBallblast[3].getwidth()*k,
			imgBallblast[3].getheight()*k,true);
	}
	for (int i = 0; i < 20; i++)
	{
		sprintf_s(name, sizeof(name), "res/zm_dead/%d.png", i + 1);
		loadimage(&imgZMdead[i], name);
	}
	for (int i = 0; i < 21; i++)
	{
		sprintf_s(name, sizeof(name), "res/zm_eat/%d.png", i + 1);
		loadimage(&imgZMEat[i], name);
	}
	for (int i = 0; i < 11; i++)
	{
		sprintf_s(name, sizeof(name),"res/zm_stand/%d.png", i + 1);
		loadimage(&imgZmstand[i], name);
	}
}
void drawZM()
{
	int zmCount = sizeof(zms) / sizeof(zms[0]);
	for (int i = 0; i < zmCount; i++)
	{
		if (zms[i].mark)
		{
			/*IMAGE* img = &imgZM[zms[i].frameindex];*/
			/*IMAGE* img = (zms[i].dead) ? imgZMdead : imgZM;
			img += zms[i].frameindex;*/
			IMAGE* img = NULL;
			if (zms[i].dead)
			{
				img = imgZMdead;
			}
			else if (zms[i].eating)
			{
				img = imgZMEat;
			}
			else
			{
				img = imgZM;
			}
			img += zms[i].frameindex;
			putimagePNG(zms[i].x, zms[i].y-img->getheight(), img);
		}
	}
	
}
void drawsunshines()
{
	int ballMax = sizeof(balls) / sizeof(balls[0]);
	for (int i = 0; i < ballMax; i++)
	{
		/*if (balls[i].mark || balls[i].xoff)*/
		if(balls[i].mark)
		{
			IMAGE* img = &imgSunshineBall[balls[i].frameindex];
			/*putimagePNG(balls[i].x, balls[i].y, img);*/
			putimagePNG(balls[i].pCur.x, balls[i].pCur.y, img);
		}
	}
}
void drawcards()
{
	for (int i = 0; i < Cards_COUNT; i++)
	{
		int x = 368 + i * 64;
		int y = 4;
		putimagePNG(x, y, &img_cards[i]);
	}
}
void drawplant()
{
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			if (map[i][j].type > 0)
			{
				/*int x = BASE_WIGHT + j * WIGHT_PLANT;
				int y = BASE_HEIGHT + i * HEIGHT_PLANT + 14;*/
				int planttype = map[i][j].type - 1;
				int index1 = map[i][j].frameIndex;
				putimagePNG(map[i][j].x, map[i][j].y, img_plants[planttype][index1]);

			}
		}
	}
	if (curplant > 0)
	{
		IMAGE* img = img_plants[curplant - 1][0];
		putimagePNG(curX - img->getwidth() / 2, curY - img->getheight() / 2, img);
	}
}
void drawbullets()
{
	int bulletMax = sizeof(Bullets) / sizeof(Bullets[0]);
	for (int i = 0; i < bulletMax; i++)
	{
		if (Bullets[i].mark)
		{
			if (Bullets[i].blast)
			{
				IMAGE* img = &imgBallblast[Bullets[i].frameindex];
				putimagePNG(Bullets[i].x, Bullets[i].y, img);
				printf("子弹炸开：%d %d\n", Bullets[i].x, Bullets[i].y);
			}
			else
			{
				putimagePNG(Bullets[i].x, Bullets[i].y, &imgbulltNum);
				/*static int count = 0;
				count++;
				if(count>20)
				{
					count = 0;
					printf("子弹飞出：i=%d %d %d\n", i, Bullets[i].x, Bullets[i].y);
				}*/
			}
		}

	}
}
void drawscore()
{
	char scoreText[8];
	sprintf_s(scoreText, sizeof(scoreText), "%d", sunshine);
	outtextxy(305, 67, scoreText);
}
void updateWindow()
{
	BeginBatchDraw();
	putimage(0, 0, &img_bk);
	putimagePNG(280, 0, &img_bar);
	drawcards();
	drawplant();
	drawZM();
	drawsunshines();
	drawbullets();
	drawscore();
	EndBatchDraw();
}
void collectSunshine(ExMessage* msg)
{
	int count = sizeof(balls) / sizeof(balls[0]);//阳光的最大数量
	int w = imgSunshineBall[0].getwidth();//阳光的宽度
	int h = imgSunshineBall[0].getheight();//阳光的高度
	for (int i = 0; i < count; i++)
	{
		if (balls[i].mark)
		{
			/*int posx = balls[i].x;
			int posy = balls[i].y;*/
			int posx = balls[i].pCur.x;
			int posy = balls[i].pCur.y;
			if (msg->x > posx && msg->x < posx + w && msg->y > posy && msg->y < posy + h)
			{
				/*printf("收集成功！\n");*/
				balls[i].statut = SUNSHINE_COLLECT;
				/*sunshine += 25;*/
				mciSendString("play res/sunshine.mp3", 0, 0, 0);
				/*float desty = 0;
				float destx = 262;
				float angle = atan((posy - desty) / (posx - destx));
				balls[i].xoff = cos(angle) * 4;
				balls[i].yoff = sin(angle) * 4;*/
				balls[i].p1 = balls[i].pCur;
				balls[i].p4 = vector2(262, 0);
				balls[i].t = 0;
				float distance = dis(balls[i].p1 - balls[i].p4);
				float off = 8;
				balls[i].speed = 1.0 / (distance/off);
				
			}
		}
	}
}
void uerClick()
{
	ExMessage msg;
	static int flag = 0;
	if (peekmessage(&msg))
	{
		if (msg.message == WM_LBUTTONDOWN)
		{
			if (msg.x > 368 && msg.x < 368 + 64 * Cards_COUNT  && msg.y < 96&&sunshine>=50)
			{
				int index = (msg.x - 368) / 64;
				curplant = index+1;
				flag = 1;
			}
			else
			{
				collectSunshine(&msg);
			}
		}
		else if (msg.message == WM_MOUSEMOVE && flag == 1)
		{
			curX = msg.x;
			curY = msg.y;
		}
		else if (msg.message == WM_LBUTTONUP&&flag==1)
		{
			if(msg.x> BASE_WIGHT &&msg.x<WIGHT&&msg.y>HEIGHT_PLANT &&msg.y<489)
			{
				/*sunshine -= 50;*/
				int row = (msg.y - BASE_HEIGHT) / HEIGHT_PLANT;
				int col = (msg.x - BASE_WIGHT) / WIGHT_PLANT;
				int ZMcol = (Curzmx - BASE_WIGHT) / WIGHT_PLANT;
				int ZMrow=(Curzmy-BASE_HEIGHT) / HEIGHT_PLANT;
				if (map[row][col].type == 0/*&& ZMcol!=col&&ZMrow!=row*/)
				{
					if(curplant==Card_TWO&&sunshine>=100)
					{
						map[row][col].type = curplant;
						map[row][col].frameIndex = 0;
						map[row][col].x = BASE_WIGHT + col * WIGHT_PLANT;
						map[row][col].y = BASE_HEIGHT + row * HEIGHT_PLANT + 14;
						sunshine -= 100;
					}
					if (curplant == Card_TWO+1&&sunshine>=50)
					{
						map[row][col].type = curplant;
						map[row][col].frameIndex = 0;
						map[row][col].x = BASE_WIGHT + col * WIGHT_PLANT;
						map[row][col].y = BASE_HEIGHT + row * HEIGHT_PLANT + 14;
						sunshine -= 50;
					}
				}
			}
			
			curplant = 0;
			flag = 0;

		}
	}
}
void createSunshine()
{
	static int count = 0;
	static int fre = 400;
	count++;
	if(count>=fre)
	{
		fre = 200 + fre % 200;
		count = 0;
		int ballMax = sizeof(balls) / sizeof(balls[0]);
		int i;
		for (i = 0; i < ballMax && balls[i].mark; i++);

		if (i >= ballMax)
			return;
		balls[i].mark = true;
		balls[i].frameindex = 0;
		/*balls[i].x = rand() % (WIGHT - 260) + 260;
		balls[i].y = rand() % 60;
		balls[i].destY = (rand() % 3) * 90 + 200;*/
		balls[i].timecount = 0;
		/*balls[i].xoff = 0;
		balls[i].yoff = 0;*/
		balls[i].statut = SUNSHINE_DOWN;
		balls[i].t = 0;
		balls[i].p1 = vector2(260 + rand() % (WIGHT - 260), 60);
		balls[i].p4 = vector2(balls[i].p1.x, 200 + (rand() % 4) * 90);
		int off = 2;
		float distance = balls[i].p4.y - balls[i].p1.y;
		balls[i].speed = 1.0 / (distance / off);
	}
	//向日葵生产阳光
	int ballMax = sizeof(balls) / sizeof(balls[0]);
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			if (map[i][j].type == Card_TWO+1)
			{
				map[i][j].timer++;
				if (map[i][j].timer > 200)
				{
					map[i][j].timer = 0;
					int k;
					for (k = 0; k < ballMax&&balls[k].mark; k++)
					{

					}
					if (k >= ballMax)
					{
						return;
					}
					balls[k].mark = true;
					balls[k].p1 = vector2(map[i][j].x, map[i][j].y);
					int w = (100 + rand() % 51) * (rand() % 2 ? 1 : -1);
					int h = img_plants[Card_TWO][0]->getheight() - imgSunshineBall[0].getheight();
					balls[k].p4 = vector2(map[i][j].x + w,map[i][j].y + h);
					balls[k].p3 = vector2(balls[k].p1.x + w * 0.7,balls[k].p1.y -50);
					balls[k].p2 = vector2(balls[k].p1.x + w * 0.3,balls[k].p1.y - 100);
					balls[k].statut = SUNSHINE_RPODUCT;
					balls[k].speed = 0.05;
					balls[k].t = 0;
				}
			}
		}
	}
}
void updateSunshine()
{
	int ballMax = sizeof(balls) / sizeof(balls[0]);
	for (int i = 0; i < ballMax; i++)
	{
		if (balls[i].mark)
		{
			balls[i].frameindex = (balls[i].frameindex + 1) % 29;
			if (balls[i].statut == SUNSHINE_DOWN)
			{
				/*printf("阳光下落！\n");*/
				struct sunshineBall* sun = &balls[i];
				sun->t += sun->speed;
				sun->pCur = sun->p1 + sun->t * (sun->p4 - sun->p1);
				if (sun->t >= 1)
				{
					sun->statut = SUNSHINE_GROUND;
					sun->timecount = 0;
				}
			}
			else if (balls[i].statut == SUNSHINE_GROUND)
			{
				/*printf("阳光停下！\n");*/
				balls[i].timecount++;
				if (balls[i].timecount > 100) 
				{
					balls[i].mark = false;
					balls[i].timecount = 0;
				}
			}
			else if (balls[i].statut == SUNSHINE_COLLECT)
			{
				/*printf("开始收集！\n");*/
				struct sunshineBall* sun = &balls[i];
				sun->t += sun->speed;
				sun->pCur = sun->p1 + sun->t * (sun->p4 - sun->p1);
				if (sun->t > 1)
				{
					sun->mark = false;
					sunshine += 25;
				}
			}
			else if (balls[i].statut == SUNSHINE_RPODUCT)
			{
				struct sunshineBall* sun = &balls[i];
				sun->t += sun->speed;
				sun->pCur = calcBezierPoint(sun->t, sun->p1, sun->p2, sun->p3, sun->p4);
				if (sun->t >= 1)
				{
					sun->statut = SUNSHINE_GROUND;
					sun->timecount = 0; 
				}
			}
			/*balls[i].frameindex = (balls[i].frameindex + 1) % 29;
			if(balls[i].timecount==0)
			{
				balls[i].y += 4;
			}
			if (balls[i].y > balls[i].destY)
			{
				balls[i].timecount++;
				if(balls[i].timecount>100)
				{
					balls[i].mark = false;
				}
			}*/
		}
		/*else if (balls[i].xoff)
		{
			float desty = 0;
			float destx = 262;
			float angle = atan((balls[i].y - desty) / (balls[i].x - destx));
			balls[i].xoff = cos(angle) * 4;
			balls[i].yoff = sin(angle) * 4;
			balls[i].x -= 2*balls[i].xoff;
			balls[i].y -= 2*balls[i].yoff;
			if (balls[i].x < 272 || balls[i].y < 0)
			{
				balls[i].xoff = 0;
				balls[i].yoff = 0;
				sunshine += 25;
			}
		}*/
	}
}
void createZM()
{
	static int zmFre = 400;
	static int count = 0;
	count++;
	if (count > zmFre)
	{
		count = 0;
		zmFre = rand() % 200 + 200;
		int i;
		int zmMax = sizeof(zms) / sizeof(zms[0]);
		for (i = 0; i < zmMax && zms[i].mark; i++);
		if (i < zmMax)
		{
			memset(&zms[i], 0, sizeof(zms[i]));
			zms[i].dead = false;
			zms[i].mark = true;
			zms[i].x = WIGHT;
			zms[i].row = rand() % 3;
			zms[i].y = 172 + (1 + zms[i].row) * 100;
			zms[i].speed = 6;
			zms[i].blood = 100;
		}
	}
}
void updateZM()
{
	int zmMax = sizeof(zms) / sizeof(zms[0]);
	static int count = 0;
	count++;
	if(count>4)
	{
		count = 0;
		for (int i = 0; i < zmMax; i++)
		{
			if (zms[i].mark)
			{
				zms[i].x -= zms[i].speed;
				Curzmx = zms[i].x;
				Curzmy = zms[i].y;
				if (zms[i].x < 150)
				{
					printf("GAME OVER\n");
					/*mciSendString("paly res/lose.mp3", 0, 0, 0)*/;
					mciSendString("play res/sunshine.mp3", 0, 0, 0);
					MessageBox(NULL, "over", "over", 0);
					exit(0);
				}
			}
		}
	}
	static int count2 = 0;
	count2++;
	if(count2>3)
	{ 
		count2 = 0;
		for (int i = 0; i < zmMax; i++)
		{
			if (zms[i].mark)
			{
				if (zms[i].dead)
				{
					zms[i].frameindex++;
					if (zms[i].frameindex >= 20)
					{
						zms[i].mark = false;
					}
				}
				else if (zms[i].eating)
				{
					zms[i].frameindex = (zms[i].frameindex + 1) % 21;
				}
				else
				{
					zms[i].frameindex = (zms[i].frameindex + 1) % 22;
				}
			}
		}
	}
}
void shoot()
{
	int lines[3] = { 0 };
	int zmCount = sizeof(zms) / sizeof(zms[0]);
	int dangerX = WIGHT - imgZM[0].getwidth();
	int bulletMax = sizeof(Bullets) / sizeof(Bullets[0]);
	for (int i = 0; i < zmCount; i++)
	{
		if (zms[i].mark && zms[i].x < dangerX)
		{
			lines[zms[i].row] = 1;
		}
	}
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			if (map[i][j].type == (Card_ONE + 1) && lines[i])
			{
				static int count = 0;
				count++;
				if (count > 80)
				{
					count = 0; 
					int k=0;
					for (k = 0; k < bulletMax && Bullets[k].mark; k++)
						;
					if (k < bulletMax)
					{
						Bullets[k].blast = false;
						Bullets[k].frameindex = 0;
						Bullets[k].mark = true;
						Bullets[k].row = i;
						Bullets[k].speed = 5;
						int plantx = 81 * j + 256;
						int planty = 102 * i + 179+14;
						/*printf("%d %d\n", plantx, planty);*/
						Bullets[k].x = plantx + img_plants[0][0]->getwidth()-10;
						Bullets[k].y = planty + 5;
						printf("子弹已初始化:k=%d %d %d\n",k, Bullets[k].x, Bullets[k].y);
					}
				}
			}
		}
	}
}
void updateBullet()
{
	int bulletMax = sizeof(Bullets) / sizeof(Bullets[0]);
	for (int i = 0; i < bulletMax; i++)
	{
		if (Bullets[i].mark)
		{
			Bullets[i].x += Bullets[i].speed;
			if (Bullets[i].x > WIGHT)
			{
				Bullets[i].mark = false;
			}
			if (Bullets[i].blast)
			{
				printf("子弹碰撞检测\n");
				Bullets[i].frameindex++;
				if (Bullets[i].frameindex >4)
				{
					Bullets[i].mark = false;
				}
			}
		}
	}
}
void checkBulletTozm()
{
	for (int i = 0; i < bcount; i++)
	{
		if (Bullets[i].mark == false || Bullets[i].blast)
		{
			continue;
		}
		for (int j = 0; j < zcount; j++)
		{
			/*printf("击中僵尸\n");*/
			if (zms[j].mark == false)
			{
				continue;
			}
			int x1 = zms[j].x + 50;
			int x2 = zms[j].x + 100;
			int x = Bullets[i].x;
			if (zms[j].row == Bullets[i].row && x > x1 && x < x2 && zms[j].dead == false)
			{
				/*printf("击中僵尸\n");*/
				zms[j].blood -= 20;
				Bullets[i].speed = 0;
				Bullets[i].blast = true;
				if (zms[j].blood <= 0)
				{
					zms[j].dead = true;
					zms[j].speed = 0;
					zms[j].frameindex = 0;
				}
				break;
			}
		}
	}
}
void checkZmToPlant()
{
	static int flag=0;
	for (int i = 0; i < zcount; i++)
	{
		if (zms[i].dead /*|| zms[i].mark == false*/)
		{
			/*if(flag>0)
			{
				flag--;
			}*/
			continue;
		}
		/*if (zms[i].mark)
		{
			flag++;
		}*/
		int row = zms[i].row;
		for (int k = 0; k < 9; k++)
		{
			if (map[row][k].type == 0)
				continue;
			int plantx1 = BASE_WIGHT + k * WIGHT_PLANT + 10;
			int plantx2 = BASE_WIGHT + k * WIGHT_PLANT + 60;
			/*int planty1 = BASE_HEIGHT + i * HEIGHT_PLANT ;
			int planty2 = BASE_HEIGHT + i * HEIGHT_PLANT + 102;*/
			int ZMx = zms[i].x + 80;
			int ZMy = zms[i].y;
			if (ZMx > plantx1 && ZMx < plantx2)
			{
				/*flag++;*/
				if (map[row][k].catched)
				{
					map[row][k].deadTime ++;
					/*zms[i].frameindex++;*/
					if (map[row][k].deadTime >= 200)
					{
						zms[i].eating = false;
						zms[i].frameindex = 0;
						zms[i].speed = 4;
						map[row][k].catched = false;
						map[row][k].deadTime = 0;
						map[row][k].type = 0;
						flag = 0;
					}
				}
				else
				{
					zms[i].eating = true;
					zms[i].frameindex = 0;
					zms[i].speed = 0;
					map[row][k].catched = true;
					map[row][k].deadTime = 0;
				}
			}
		}
	}
}
void collisionCheck()
{
	checkBulletTozm();
	checkZmToPlant();
}
void updateplant()
{
	static int count = 0;
	count++;
	if (count > 2)
	{
		count = 0;
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 9; j++)
			{
				if (map[i][j].type > 0)
				{
					map[i][j].frameIndex++;
					int plantType = map[i][j].type - 1;
					int index2 = map[i][j].frameIndex;
					if (img_plants[plantType][index2] == NULL)
					{
						map[i][j].frameIndex = 0;
					}
				}
			}
		}
	}
	createSunshine();
	updateSunshine();
	createZM();
	updateZM();
	shoot();
	updateBullet();
	collisionCheck();//子弹的碰撞检测
}
void startUI()
{
	IMAGE img_menubk,img_menu1,img_menu2;
	loadimage(&img_menubk, "res/menu.png");
	loadimage(&img_menu1, "res/menu1.png");
	loadimage(&img_menu2, "res/menu2.png");
	int flag1 = 0;
	while (1)
	{
		ExMessage msg;
		BeginBatchDraw();
		putimage(0, 0, &img_menubk);
		putimagePNG(474, 75, flag1?&img_menu2:&img_menu1);
		if (peekmessage(&msg))
		{
			if (msg.message == WM_LBUTTONDOWN)
			{
				if (msg.x > 474 && msg.x < 300 + 474 && msg.y>75 && msg.y < 75 + 140)
				{
					flag1 = 1;
				}
			}
			else if (msg.message == WM_LBUTTONUP && flag1)
			{
				EndBatchDraw();
				return;
			}
		}
		EndBatchDraw();
	}
}