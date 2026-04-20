#pragma once

#include "Block.h"
#include<graphics.h>
#include<vector>
using namespace std;


class Tetris
{	
public:
	// 构造函数
	Tetris(int rows,int cols,int left,int top,int blockSize);// 构造函数，初始化行、列、边距、块大小
	~Tetris(); // 声明析构函数
	void init();// 初始化游戏
	void play();// 开始游戏
	
private:// 私有函数

	void keyEvent();// 处理用户输入
	void updateWindow();// 渲染游戏画面

	int getDlay();// 返回距离上一次调用函数，间隔了多少时间
	
	void drop();// 方块下落
	void clearLine();// 消除行
	void moveLeftRight(int offset);// 方块左右移动
	void rotate();// 方块旋转

	void drawScore();// 绘制分数+等级信息

	void saveScore();// 保存最高分数

	void checkGameOver();// 检测游戏是否结束

	void displayGameOver();// 显示游戏结束界面	

private:// 私有变量

	int delayTime;// 游戏延时时间
	bool update;// 判断是否需要渲染更新


	vector<vector<int>> Map;// 游戏地图
	int rows;// 行数
	int cols;// 列数
	int leftMargin;// 左边距
	int topMargin;// 上边距
	int blockSize;// 方块大小

	int score;// 当前分数
	int highestScore;// 最高分数
	int level;// 当前关卡
	int linesCleared;// 已消除行数


	IMAGE imgBg;// 背景图片

	IMAGE imgGameOver;// 游戏结束图片
	IMAGE imgGameWin;// 游戏胜利图片

	Block* currentBlock;// 当前方块
	Block* nextBlock;// 预告方块
	Block bakupBlock;// 备份方块：在当前方块移动或旋转前，备份当前方块的上一次合法位置

	bool gameOverFlag;// 游戏结束标志

	
};

