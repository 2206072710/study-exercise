#include<SFML/Graphics.hpp>
#include<time.h>
#include<iostream>
using namespace sf;
//记录方块位置
const int M = 20;
const int N = 10;
const int B = 6;//右边侧栏，显示下个方块形状与得分、难度等游戏信息
int field[M][N];//游戏场地数组，0表示空白位置，非0表示已有方块位置
//记录方块的四个小方块的坐标
struct Point{
	int x, y;
} a[4], b[4],c[4];
//显示所有方块的形状
int figures[7][4] ={
	1,3,5,7, // I
	2,4,5,7, // Z
	3,5,4,6, // S
	3,5,4,7, // T
	2,3,5,7, // L
	3,5,7,6, // J
	2,3,4,5, // O
};

//检查方块是否可以移动，可移动返回真，否则返回假
bool check() {
	for (int i = 0; i < 4; i++)
		if (a[i].x < 0 || a[i].x >= N || a[i].y >= M)
			return 0;
		else if (field[a[i].y][a[i].x])//检查是否与已有方块重叠
			return 0;
	return 1;
}
//主函数
int main() {
	srand(time(0));//随机数种子，每次运行程序生成不同的随机数

	RenderWindow window(VideoMode(576, 720), "Game");//创建窗口，标题为Game，大小为320*480

	Texture t;//创建纹理对象

	t.loadFromFile("D:/desktop/zijie/tetris-game/resources/images/etris.png");//加载纹理图片

	Sprite s(t);//创建精灵对象，并将纹理应用到精灵上
	Sprite v(t);//创建精灵对象，用于分割屏幕

	s.setTextureRect(IntRect(0, 0, 36, 36));//设置精灵的纹理矩形区域
	v.setTextureRect(IntRect(0, 0, 4, 36));//设置分割线的纹理区域

	int dx = 0;//水平移动方向

	bool rotate = 0;//旋转标志

	int colorNum = 1;//方块颜色编号
	int colorNum_future=2;//下一个方块的颜色编号
	int colorNum_past=2;
	bool first = 1;
	int n_future=0;//旧形状编号
	int n_now=0;//当前形状编号

	int difficulty = 1;//游戏难度设置
	int score = 0;//游戏分数
	int score_all=0;//游戏总得分

	//文本显示
	Font font;
	if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
		return -1;
	}
	Text text;//文本对象
	Text text2;//难度显示
	text.setFont(font);//字体设置
	text.setCharacterSize(36);//文字大小
	text.setFillColor(Color::Black);//文字颜色
	text.setPosition(396, 576);//文字位置
	
	text2.setFont(font);//字体设置
	text2.setCharacterSize(36);//文字大小
	text2.setFillColor(Color::Black);//文字颜色
	text2.setPosition(396, 640);//文字位置

	float timer = 0, delay = 0.6/difficulty;//计时器和延迟时间

	Clock clock;//创建时钟对象

	//游戏主循环
	while(window.isOpen()) {
		text.setString(std::to_string(score_all));//文字内容，需放到循环内，以更新文字内容
		text2.setString("difficulty"+ std::to_string(difficulty));
	
		float time = clock.getElapsedTime().asSeconds();/*获取上一次循环到现在的时间，
		第一次为从创建时钟对象到现在的时间*/
		clock.restart();//重启时钟

		timer += time;//更新计时器

		Event e;//创建事件对象

		//处理事件
		while(window.pollEvent(e)) {

			if(e.type == Event::Closed)
				window.close();

			//不使用isKeyPressed函数处理左右和旋转按键，以支持形状微微调整
			if (e.type == Event::KeyPressed) {
				if (e.key.code == Keyboard::Up)
					rotate = true;
				else if (e.key.code == Keyboard::Left)
					dx = -1;//左移
				else if (e.key.code == Keyboard::Right)
					dx = 1;//右移
			}
		}

		for(int i = 0; i < 4; i++) {

			b[i] = a[i];//备份当前方块位置

			a[i].x += dx;//尝试水平移动
			
		}
		//检查是否可以移动，不可以则还原位置
		if(!check()) {

			for (int i = 0; i < 4; i++)

				a[i] = b[i];
		}
		/*按下下键，加快下落速度,因为一秒很多帧率，而人反应速度有限，
		所以选择isKeyPressed函数用于及时反馈按键效果，否则会感觉按下下键没有反应*/

		if(Keyboard::isKeyPressed(Keyboard::Down)) {

			delay = 0.05;//加快下落速度

		} else {

			delay = 0.6 / difficulty;//设置或恢复正常下落速度
		}
		//尝试旋转方块
		if (rotate) {

			Point p = a[1]; //旋转中心点

			//旋转方块
			for (int i = 0; i < 4; i++) {
				int x = a[i].y - p.y;
				int y = a[i].x - p.x;
				a[i].x = p.x - x;
				a[i].y = p.y + y;
			}

			//检查是否可以旋转，不可以则还原位置
			if(!check()) {
				for (int i = 0; i < 4; i++)
					a[i] = b[i];
			}
		}

		//自动下落方块
		if(timer > delay) {

			//尝试下落方块
			for (int i = 0; i < 4; i++) {
				b[i] = a[i];
				a[i].y += 1;
			}

			//检查是否可以下落，不可以则还原位置并将方块固定在场地上
			if(!check()) {
				for (int i = 0; i < 4; i++){
					if (first) {
						field[b[i].y][b[i].x] = colorNum;//将方块颜色编号存入场地数组，后续绘制已有方块使用
					}
					else {
						field[b[i].y][b[i].x] = colorNum_past;//将方块颜色编号存入场地数组，后续绘制已有方块使用
					}
				}

					
				colorNum_past = colorNum_future;
				colorNum_future = 1 + rand() % 7;//生成新未来方块颜色编号
				n_now = n_future;
			    n_future = rand() % 7;//生成新的方块形状编号

					//初始化新方块形状
				    for (int i = 0; i < 4; i++) {
						if (first) {
							a[i].x = figures[n_future][i] % 2;
							a[i].y = figures[n_future][i] / 2;
						}
						else {
							a[i].x = figures[n_now][i] % 2;
							a[i].y = figures[n_now][i] / 2;
							
						}
						
						c[i].x = figures[n_future][i] % 2;
						c[i].y = figures[n_future][i] / 2;
				    }
					
			}
			//重置计时器
			timer = 0;
			first = 0;
		}
		//检查并删除已填满的行

		int k = M - 1;//从底部开始检查行，k记录当前应放置未填满方块行的位置

		for (int i = M - 1; i > 0; i--) {//逐行检查
			int count = 0;
			for (int j = 0; j < N; j++) {//检查第i行是否填满
				if (field[i][j]) {//逐个检测第i行的每一列是否有方块，有则计数器加一
					count++;
				}
				field[k][j] = field[i][j];//将未填满的方块行下移至k行
				
				

			}
			if (count < N)//计数器小于列数，表示该行已存在未填满的方块行，k上移
				k--;
			else if (count == N) {
				score += 10;
				score_all += 10;

				if (score == 100) {
					difficulty += 1;
					score = 0;
				}
			}
		}
		
		//重置旋转和移动标志与下落速度
		dx = 0;
		rotate = 0;
		
		//绘制屏幕
		window.clear(Color::White);

		//绘制已固定的方块
		for (int i = 0; i < M; i++) {

			for (int j = 0; j < N; j++) {

				if (field[i][j] == 0) continue;//跳过空白位置
				
				s.setTextureRect(IntRect(field[i][j] * 37.75, 0, 36, 36));//设置场地内固定方块的纹理矩形区域

				s.setPosition(j * 36, i * 36);//设置固定方块位置

				window.draw(s);
			}
		}
		//绘制当前下落的方块
		if (first) {

			for (int i = 0; i < 4; i++) {
				a[i].x = figures[0][i] % 2;
				a[i].y = figures[0][i] / 2;
				s.setPosition(a[i].x * 36, a[i].y * 36);

				s.setTextureRect(IntRect(colorNum * 37.75, 0, 36, 36));
				
				window.draw(s);
				
				
			}
		}
		else {
			for (int i = 0; i < 4; i++) {

				s.setPosition(a[i].x * 36, a[i].y * 36);

				s.setTextureRect(IntRect(colorNum_past * 37.75, 0, 36, 36));

				window.draw(s);
			}
		}

		
		//绘制下一个方块
		for (int i = 0; i < 4; i++) {
			c[i].x = figures[n_future][i] % 2;
			c[i].y = figures[n_future][i] / 2;

			s.setPosition((c[i].x+11)*36, (c[i].y + 4)*36);

			s.setTextureRect(IntRect(colorNum_future * 37.75, 0, 36, 36));
			if (!check()) {
				window.close();//如果新方块无法放置，说明游戏结束，关闭窗口
			}

			window.draw(s);
			
		}
		//绘制分割线
		for (int i = 0; i < 20; i++) {
			v.setPosition(360, i * 36);
			
			window.draw(v);
		}
		window.draw(text);//文字对象绘制
		window.draw(text2);//文字对象绘制
		window.display();
	}
}