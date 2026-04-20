#include "Block.h"
#include <stdlib.h>


IMAGE* Block::imgs[7] = {NULL,};//7种方块的图片
int Block::size = 36;//图片大小


Block::Block()//构造函数初始化：方块的初始形态
{

	//制作7种方块图片（只制作一次）
	if (imgs[0] == NULL) {
		IMAGE imgTmp;//临时图片变量
		loadimage(&imgTmp, "res/tiles.png");
		// 检查图片是否加载成功
		if (imgTmp.getwidth() == 0 || imgTmp.getheight() == 0) {
			// 加载失败：可以处理错误或返回（这里保留默认 imgs 为 NULL）
		} else {
			SetWorkingImage(&imgTmp);//设置工作图片为临时图片

			for (int i = 0; i < 7; i++) {//切割出7种方块图片
				imgs[i] = new IMAGE;//为每种方块图片分配内存
				getimage(imgs[i], i * size, 0, size, size);//从大方块图片中切割获取每种方块图片
			}
			SetWorkingImage();//恢复工作图片为默认设备
		}
	}


	int blocks[7][4] = {//俄罗斯方块7种方块的初始形态
		{1,3,5,7}, // I  -> 1
		{2,4,5,7}, // Z	 -> 2	
		{3,5,4,6}, // S  -> 3
		{3,5,4,7}, // T	 -> 4	
		{2,3,5,7}, // L	 -> 5
		{3,5,7,6}, // J	 -> 6
		{2,3,4,5}  // O  -> 7
	};

	//随机生成一种方块
	blockType = 1 + rand() % 7;//生成1-7的随机数,分别表示7种方块类型

	

	//初始化 小方块坐标 smallBlocks
	for (int i = 0; i < 4; i++)//遍历4个小方块可能会出现的坐标
	{
		int value = blocks[blockType - 1][i];
		smallBlocks[i].row = value / 2;
		smallBlocks[i].col = value % 2;
	}

	img = imgs[blockType - 1];//设置当前方块图片（可能为 null，如果图片加载失败）
}


void Block::drop()
{	
	for(int i=0;i<4;i++) {
		smallBlocks[i].row++;//所有小方块行坐标加1
	}
}


void Block::draw(int leftMargin, int topMargin)
{
	for (int i = 0; i < 4; i++) {//遍历4个小方块
		int x = leftMargin + smallBlocks[i].col * size;//计算小方块绘制位置x坐标
		int y = topMargin + smallBlocks[i].row * size;//计算小方块绘制位置y坐标
		if (img) putimage(x, y, img);//输出绘制的小方块（保护性检查）
	}
}

IMAGE** Block::getImges()
{
	return imgs;//返回方块图片数组
}

Block& Block::operator=(Block const& other)//重载赋值运算符,用于方块备份
{
	if (this == &other) return *this;
	this->blockType = other.blockType;
	for(int i=0;i<4;i++) {
		this->smallBlocks[i] = other.smallBlocks[i];
	}
	this->img = other.img;
	return *this;
}

bool Block::blockInMap(const vector<vector<int>>& Map)//判断方块是否在地图内
{
	// 防御性检查
	if (Map.empty() || Map[0].empty()) return false;

	int rows = static_cast<int>(Map.size());//行数
	int cols = static_cast<int>(Map[0].size());//列数

	//遍历方块的四个小方块,判断是否方块的行列坐标是否超过行列边界，或者位置已被占用，返回false
	for(int i=0;i<4;i++) {
		if (smallBlocks[i].row < 0 || smallBlocks[i].row >= rows ||
			smallBlocks[i].col < 0 || smallBlocks[i].col >= cols ||
			Map[smallBlocks[i].row][smallBlocks[i].col] != 0) {
			return false;
		}
	}
	return true;
}

void Block::solidify(vector<vector<int>>& Map)
{
	// 防御性边界检查以避免写越界
	if (Map.empty() || Map[0].empty()) return;

	int rows = static_cast<int>(Map.size());//行数
	int cols = static_cast<int>(Map[0].size());//列数

	for (int i = 0; i < 4; i++) {//遍历方块的四个小方块,把方块固定在地图上
		if (smallBlocks[i].row >= 0 && smallBlocks[i].row < rows &&
			smallBlocks[i].col >= 0 && smallBlocks[i].col < cols) {
			Map[smallBlocks[i].row][smallBlocks[i].col] = blockType;
		}
	}
}

int Block::getBlockType()
{
	return blockType;
}

void Block::moveLeftRight(int offset)
{
	for(int i=0;i<4;i++) {
		smallBlocks[i].col += offset;//所有小方块列坐标加offset
	}
}


void Block::rotate()
{
	point center = smallBlocks[1];//以第二个小方块为旋转中心

	for (int i = 0; i < 4; i++) {
		point temp = smallBlocks[i];//备份当前小方块坐标

		smallBlocks[i].col = center.col - (temp.row - center.row);//计算旋转后 列坐标
		smallBlocks[i].row = center.row + (temp.col - center.col);//计算旋转后 行坐标
	
	}
}

// 释放 imgs 的函数（在程序结束或你需要清理时调用）
void Block::cleanupImgs()
{
	for (int i = 0; i < 7; ++i) {
		if (imgs[i]) {
			delete imgs[i];
			imgs[i] = nullptr;
		}
	}
}
