/*开发日志
* 1.创建项目
* 2.导入素材
* 3.c++开发
* 4.设计c++项目的模块
*		{（设计类）
*			1.Block 方块类
*			2.Tetris 俄罗斯方块类
*		}
* 5.设计各个模块的主要接口
* 6.启动游戏主循环
*/


#include <iostream>
#include "Tetris.h"

int main()
{
	Tetris game(20, 10, 263, 133, 36);//创建游戏对象，行，列，左边界，上边界和方块大小
	game.play();//开始游戏
	return 0;
}





