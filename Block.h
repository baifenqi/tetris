#pragma once
#include<graphics.h>
#include<vector>

using namespace std;

struct point
{
	int row;
	int col;
};

class Block
{
	public:
		//构造函数
		Block();//构造函数初始化：
		void drop();//方块下落
		void moveLeftRight(int offset);//方块左右移
		void rotate();//方块旋转
		void draw(int leftMargin, int topMargin);//绘制方块,边界
		static IMAGE** getImges();//获取方块图片数组

		// 返回可变引用，符合常规赋值语义
		Block& operator = (Block const& b);//重载赋值运算符,用于方块备份

		bool blockInMap(const vector<vector<int>>& Map);//判断方块是否在地图内

		void solidify(vector<vector<int>>& Map);//把方块固定在地图上，“固化”函数\

		int getBlockType();//获取方块类型

		// 释放静态图片资源（程序结束时调用）
		static void cleanupImgs();

private:
		int blockType;//方块类型
		point smallBlocks[4];//方块的四个小方块坐标
		IMAGE *img;

		static IMAGE* imgs[7];//7种方块的图片
		static int size;//图片大小


};

