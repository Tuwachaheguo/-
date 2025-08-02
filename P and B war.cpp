#define _CRT_SECURE_NO_WARNINGS
#include"PandB war.h"

int main()
{
	gameIint();
	startUI();
	viewScence();
	int timer = 0;
	bool Flag = true;
	while(1)
	{
		uerClick();
		timer +=getDelay();
		if (timer > 30)
		{
			Flag = true;
			timer = 0;
		}
		if(Flag)
		{
			Flag = false;
			updateWindow();
			updateplant();
		}
		
	}
	/*getchar();*/
	system("pause");
	return 0;
}