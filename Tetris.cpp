#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include "Tetris.h"
#include "Block.h"

#include<iostream>//输入输出流头文件
#include <windows.h>//Windows API头文件
#include <time.h>//时间函数头文件
#include <stdlib.h>//标准库头文件，包含随机数函数
#include<conio.h>//控制台输入输出头文件
#include<fstream>//文件流头文件

#include<mmsystem.h>//多媒体系统头文件，包含时间函数

#pragma comment(lib,"winmm.lib")//链接多媒体库，使用其中的时间函数

#define  RECORDER_FILE "res/recorder.txt"//最高分数文件路径

#define MAX_LEVEL 5//最大关卡数
const int SPEED_NORMAL[MAX_LEVEL] = { 500,400,300,150.100 };//ms
const int SPEED_QUICK= 30;//ms



Tetris::Tetris(int rows, int cols, int left, int top, int blockSize)// 构造函数，初始化行、列、边距、块大小
{
	this->rows = rows;
	this->cols = cols;
	this->leftMargin = left;
	this->topMargin = top;
	this->blockSize = blockSize;

	this->update = false; // 初始化渲染标志

	// 初始化当前方块和预告方块指针
	this->currentBlock = nullptr;
	this->nextBlock = nullptr;

	for(int i=0;i<rows;i++) {
		vector<int> mapRow;
		for(int j=0;j<cols;j++) {
			mapRow.push_back(0);
		}
		Map.push_back(mapRow);
	}
}

Tetris::~Tetris()
{
	// 释放堆对象与静态图片
	if (currentBlock) {
		delete currentBlock;
		currentBlock = nullptr;
	}
	if (nextBlock) {
		delete nextBlock;
		nextBlock = nullptr;
	}
	// 释放 Block 静态图片资源
	Block::cleanupImgs();
	// 如果使用的图形库要求释放 imgBg，请在这里调用对应销毁函数（视具体库而定）。
}

void Tetris::init()
{
	mciSendString("play res/bg.mp3 repeat", NULL, 0, NULL);//播放背景音乐，循环播放)

	delayTime = SPEED_NORMAL[0];

	//配置随机数种子
	srand((unsigned int)time(NULL));

	initgraph(938, 896);//初始化图形窗口长宽

	loadimage(&imgBg, "res/bg2.png");//加载背景图片

	loadimage(&imgGameWin, "res/win.png");//加载游戏胜利图片
	loadimage(&imgGameOver, "res/over.png");//加载游戏结束图片

	//初始化游戏地图
	char data[20][10];
	for (int i = 0; i < rows; i++) {
		for(int j = 0; j < cols; j++) {
			Map[i][j] = 0;
		}
	}
	update = false; // 确保渲染标志为 false


	score = 0;//初始化分数
	level = 1;//初始化关卡
	linesCleared = 0;//初始化已消除行数



	ifstream file(RECORDER_FILE);//打开最高分数文件
	if (!file.is_open()) {
		cout <<RECORDER_FILE<< "打开失败"  << endl;
		highestScore = 0;//文件打开失败，最高分数设为0	
	}
	else {
		file >> highestScore;//读取最高分数	
	}
	file.close();//关闭文件

	gameOverFlag = false;//初始化游戏结束标志
}








void Tetris::play()//游戏主循环
{
	init();//初始化游戏

	//创建方块
	nextBlock = new Block;//创建预告方块
	currentBlock = nextBlock;//设置当前方块为预告方块
	nextBlock = new Block;//创建新的预告方块



	int timer = 0;

	//游戏主循环
	//不断接受用户输入，更新游戏状态，渲染游戏画面
	//实现类似于游戏引擎的主循环，完成游戏的各个功能模块
	//下降，消行，移动，旋转，渲染等


	while (1)
	{
		keyEvent();//接受用户的输入，处理按键事件，实现功能如：移动，旋转等

		timer += getDlay();//统计时间延时量

		if (timer > delayTime) {

			timer = 0;//计时器清零
			drop();
			//渲染游戏画面更新
			update = true;
		}
		if (update) {
			update = false;

			//更新游戏画面
			updateWindow();

			//更新游戏数据	
			clearLine();
				
		}

		if (gameOverFlag) {
			saveScore();//保存分数

			displayGameOver();//显示游戏结束界面

			system("pause");//暂停等待用户按键

			init();//重新初始化游戏
		}
	}



}
	








void Tetris::keyEvent()//接受用户的输入
	{
		unsigned char ch;//0..225

		bool rotateFlag = false;//旋转标志


		int dx = 0;//左右移动偏移量

		if (_kbhit()) {//检测是否有按键按下

			ch = _getch();//获取用户输入的字符

			

			//按下方向键会返回两个字符，第一个是0或224，第二个才是具体的方向键值

			//按下 向上方向键，返回 224， 72
			//按下 向下方向键，返回 224， 80
			//按下 向左方向键，返回 224， 75
			//按下 向右方向键，返回 224， 77

			if (ch == 224) {//方向键的第一个字符

				ch = _getch();//获取方向键的第二个字符


				switch (ch)//通过返回的第二个字符判断具体按下了哪个方向键
				{
				case 72:
					rotateFlag = true;//按下向上键，设置旋转标志
					break;
				case 80:
					delayTime = SPEED_QUICK;//按下向下键，加快下落速度
					break;
				case 75:
					dx = -1;//按下向左键，设置左移偏移量,->向左移
					break;
				case 77:
					dx = 1;//按下向右键，设置右移偏移量,->向右移
					break;
				}
			}

		
		}

		if(rotateFlag) {// -> 实现旋转
			rotate();
			update = true;//旋转后马上渲染更新画面
		}

		if(dx != 0) {//实现左右移动
			moveLeftRight(dx);
			update = true;//移动后马上渲染更新画面
		}
	}



void Tetris::updateWindow()//渲染游戏画面
	{
		IMAGE** Imgs = Block::getImges();//获取方块图片数组

		BeginBatchDraw();//做双缓冲绘制，防止闪烁

		putimage(0, 0, &imgBg);//绘制背景图片（放在双缓冲内）

		for (int i = 0; i < rows; i++) {//绘制游戏地图,遍历每个格子绘制方块
			for(int j=0;j<cols;j++) {
				if (Map[i][j] == 0) continue;
					
				int x = leftMargin + j * blockSize;
				int y = topMargin + i * blockSize;
				if (Imgs && Imgs[Map[i][j] - 1]) putimage(x, y, Imgs[Map[i][j] - 1]);
			}
		}

		if (currentBlock) currentBlock->draw(leftMargin, topMargin);//绘制当前方块
		if (nextBlock) nextBlock->draw(689, 150);//在指定位置绘制预告方块


		drawScore();//绘制分数

		EndBatchDraw();//做双缓冲绘制，防止闪烁

	}






	// 第一次调用，返回0
	//  返回距离上一次调用函数，间隔了多少时间
	int Tetris::getDlay()
	{
		static unsigned long long lastTime = 0;

		// 使用 GetTickCount64 替代 GetTickCount，避免溢出问题
		unsigned long long curentTime = GetTickCount64();


		// 计算时间差
		if(lastTime == 0) {
			lastTime = curentTime;	
			return 0;
		}
		else {
			int rel = static_cast<int>(curentTime - lastTime);
			lastTime = curentTime;
			return rel;
		}

		return 0;
	}
	


	
	void Tetris::drop()
	{	
		bakupBlock = *currentBlock;//备份当前方块位置
		currentBlock->drop();//方块下落

		//检测当前方块位置是否合法,若不合法，恢复到备份位置
		if(!currentBlock->blockInMap(Map)) {
			//把方块固定在地图上，“固化”函数
			bakupBlock.solidify(Map);
			delete currentBlock;//删除当前方块,防止内存泄漏
			currentBlock = nextBlock;//设置当前方块为预告方块
			nextBlock = new Block;//创建新的预告方块


			//检测新生成的方块位置是否合法，若不合法，游戏结束
			checkGameOver();

		}

		delayTime = SPEED_NORMAL[level-1];//恢复正常下落速度
	}



	void Tetris::moveLeftRight(int offset)
	{	
		bakupBlock = *currentBlock;//备份当前方块位置

		currentBlock->moveLeftRight(offset);//实现方块模块的左右移动功能

		//检测当前方块位置是否合法,若不合法，恢复到备份位置
		if (!currentBlock->blockInMap(Map)) {
			*currentBlock = bakupBlock;//恢复到备份位置
		}

	}


	void Tetris::rotate()
	{
		if (currentBlock->getBlockType() == 7) return;//O型方块不需要旋转，直接返回

		bakupBlock = *currentBlock;//备份当前方块位置

		currentBlock->rotate();//实现方块模块的旋转功能

		//检测当前方块位置是否合法,若不合法，恢复到备份位置
		if (!currentBlock->blockInMap(Map)) {
			*currentBlock = bakupBlock;//恢复到备份位置
		}


	}

	


	void Tetris::clearLine()
	{	
		int lineCount = 0;//记录消除行数的计数器

		int k = rows - 1;//存储数据的行指针	
		for (int i = rows - 1; i >= 0; i--) {
			//检查第i行是否为满行
			int count = 0;//计数器，统计该行已填充的格子数

			for (int j = 0; j < cols; j++) {
				if (Map[i][j]) {
					count++;
				}
				Map[k][j] = Map[i][j];//在扫描时同时进行存储，将第i行数据复制到第k行，
			}

			if (count < cols) {
				k--;//存储行指针上移,保留该行
			}
			else {
				lineCount++;//满行，消除，计数器加一
			}

			
		}

		if (lineCount > 0) {
			
			int addscore[4] = { 10,30,60.100 };//根据消除行数，计算得分
			score += addscore[lineCount - 1];//更新分数
			
			mciSendString("play res/xiaochu1.mp3",0,0,0);//播放消行音效
			update = true;//消行后需要渲染更新画面

			level = score / 100 + 1;//根据分数更新关卡

			if (level > MAX_LEVEL) {
				gameOverFlag = true;//达到最高关卡，游戏结束	
			}

			linesCleared += lineCount;//更新已消除行数

		}

		
	}

	void Tetris::checkGameOver()
	{
		gameOverFlag =(currentBlock->blockInMap(Map) == false);//检测当前方块位置是否合法

	}

	void Tetris::saveScore()
	{
		if (score > highestScore) {
			highestScore = score;//更新最高分数

			ofstream file(RECORDER_FILE);//打开最高分数文件
			file << highestScore;//写入最高分数
			file.close();//关闭文件
		}
	}

	void Tetris::displayGameOver()//显示游戏结束界面
	{
		mciSendString("stop res/bg.mp3", 0, 0, 0);//停止背景音乐

		//判断胜利或失败
		if (level <= MAX_LEVEL) {
			putimage(262, 361, &imgGameOver);//绘制游戏结束图片
			mciSendString("play res/over.mp3", 0, 0, 0);//播放失败音效
		}
		else
		{
			putimage(262, 361, &imgGameWin);//绘制游戏胜利图片
			mciSendString("play res/win.mp3", 0, 0, 0);//播放胜利音效
		}
	

	}


	void Tetris::drawScore()
	{
		char scoreText[32];//存储分数字符串
		sprintf_s(scoreText, sizeof(scoreText), "%d", score);//将分数转换为字符串

		

		setcolor(RGB(180, 180, 180));//设置字体颜色为白色

		LOGFONT f;
		gettextstyle(&f);//获取当前字体样式
		f.lfHeight = 60;//设置字体高度
		f.lfWeight = 30;//设置字体粗细
		f.lfQuality = ANTIALIASED_QUALITY;//设置字体质量为抗锯齿

		strcpy_s(f.lfFaceName, sizeof(f.lfFaceName), _T("Segoe UI Black"));//设置字体名称
		settextstyle(&f);//应用字体样式	

		setbkmode(TRANSPARENT);//设置背景透明

		outtextxy(670, 727, scoreText);//在指定位置绘制分数
		

		sprintf_s(scoreText, sizeof(scoreText), "%d", linesCleared);//将已消除行数转换为字符串
		gettextstyle(&f);//获取当前字体样式
		int xPos = 188 - f.lfWidth * strlen(scoreText);//计算绘制位置x坐标，使其右对齐
		outtextxy(xPos, 817, scoreText);//在指定位置绘制已消除行数

		sprintf_s(scoreText, sizeof(scoreText), "%d", level);//将当前关卡转换为字符串
		gettextstyle(&f);//获取当前字体样式
		outtextxy(224-30, 727, scoreText);//在指定位置绘制当前关卡

		sprintf_s(scoreText, sizeof(scoreText), "%d", highestScore);//将最高分数转换为字符串
		outtextxy(670,817, scoreText);//在指定位置绘制最高分数

	}

	
