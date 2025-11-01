#ifndef __TABLE_H__
#define __TABLE_H__

#include <windows.h>


class WIN_TABLE
{
private:

	WNDPROC OrigWinProc;		//Указатель на оригинальный обработчик
	HBITMAP BackgroundBitmap;	//Битмап который используется в качестве холста
	HDC VirtContext;			//Контекст в который отображается таблица
	HWND Win;					//Окно в котором отображается таблица
	WORD w,h;					//Ширина и высота таблицы
	struct
	{
		COLORREF LineColor;		//Цвет линий
		int Style;				//Стиль
		int Width;				//Ширина линии
		HPEN LinePen;			//Перо для отрисовки линий
	}TypeLine;

	struct
	{
		BYTE BackgroundType;	//Тип фона
		COLORREF BkColor;		//Цвет фона
		HBRUSH BrushBackground;	//Кисть фона
		int FrameWidth;			//Ширина рамки
		COLORREF FrameColor;	//Цвет рамки
		HPEN FramePen;			//Перо рамки
		int FrameStyle;			//Тип рамки
	}TypeBackground;

public:
	enum
	{
		PAR_BAGCOLOR,			//Параметр на получение цвета фона
		PAR_FRAMECOLOR,			//Параметр на получение цвета рамки
		PAR_FRAMESTYLE,			//Параметр на получение стиля рамки
		PAR_FRAMEWIDTH,			//Параметр на получение ширины рамки
		PAR_LINEWIDTH,			//Параметр на получение ширины линий
		PAR_LINESTYLE,			//Параметр на получение стиля линий
		PAR_LINECOLOR,			//Параметр на получение цвета линии
		PAR_FRAMEENABLE,		//Параметр для проверки включёности рамки
		PAR_TYPEBACKGR			//Параметр на получение типа фона таблицы
	};

	enum
	{
		BT_SOLID,				//Тип фона: залитый
		BT_HATCH,				//Тип фона: штриховка
		BT_PATTERN,				//Тип фона: битмаповый шаблон
		BT_BITMAP				//Тип фона: битмап
	};

	WORD x,y;					//Координаты верхнего левого угла в окне
	WORD Row,Column;			//Количество строк и колонок

	//Указатель на функцию обработчик полученной таблицы
	void (*SecondDraw)(WIN_TABLE*,void *);



	////////////////Методы////////////////

	WIN_TABLE(HWND Window,WORD nw, WORD nh)
	{		
		Win = Window;
		x = y = Column = Row = 0;
		Init();
		SetBackgroundStyle(RGB(255,255,255));
		InitContext();
		SetSize(nw,nh);
		SetLineStyle();
		DrawFrame(0);
	}

	WIN_TABLE(HWND Window)
	{	
		Win = Window;
		x = y = Column = Row = 0;
		Init();
		SetBackgroundStyle(RGB(255,255,255));
		InitContext();
		RECT WindowDrawSize;
		GetWindowRect(Window,&WindowDrawSize);
		SetSize(WindowDrawSize.right - WindowDrawSize.left,WindowDrawSize.bottom - WindowDrawSize.top);
		SetLineStyle();
		DrawFrame(0);
	}

	~WIN_TABLE()
	{
		//Востанавливаем предыдущую функцию обработчика
		DeatachOnWindow();
		DeleteDC(VirtContext);
		if(BackgroundBitmap != NULL)
			DeleteObject(BackgroundBitmap);
		DeleteLinePen();
		if((TypeBackground.BrushBackground != NULL) && (TypeBackground.BackgroundType != BT_BITMAP))
			DeleteObject(TypeBackground.BrushBackground);
		DrawFrame(0);
	}
	//Получить прямоугольник определённой ячейки
	bool GetCoordCells(WORD _Row,WORD _Column,LPRECT Rect);

	//Получить столбец и строку по координатам точки
	bool GetRowColumnOnXY(LPWORD lpRow,LPWORD lpColumn,LPPOINT lpPoint);

	//Устанавливает стиль для линий
	void SetLineStyle(int Style = PS_SOLID,int Width = 1,COLORREF Color = RGB(0,0,0));

	//Отрисовка из имеющегося контекста в ячейку
	bool DrawCell(WORD _Row,WORD _Column,HDC SrcDC,LPPOINT XYCopyDC = NULL);

	//Копирует в предоставленный контекст ячейку
	bool CopyCell(WORD _Row,WORD _Column,HDC DestDC,LPPOINT XYCopyDC = NULL);

	//Задавание размеров области
	void SetSize(WORD nw,WORD nh);

	//Получение размеров области
	void GetSize(LPWORD cw,LPWORD ch);

	//Установка цвета фона
	void SetBackgroundStyle(COLORREF Color,BYTE Type = BT_SOLID,void * Fill = NULL);

	//Получение параметров таблицы
	bool GetParametr(WORD Param,LPVOID RetData);

	//Перерисовка в виртуальном контексте всей таблицы
	void Redraw(void * DrawData = NULL);

	//Параметры рамки ели таковая не нужна то Width = 0
	void DrawFrame(int Style = PS_SOLID,int Width = 0,COLORREF Color = 0);

	//Функция для отображения в окне
	void LinkToWindow();

	//После вызова в окне не отрисовывается контекст
	void DeatachOnWindow();

	//Возвращает окно в котором производится рисование
	HWND GetWindow();

	//Возврощает виртуальный контекст 
	HDC GetDrawContext();

private:

	void Init();

	void InitContext();

	void DeleteLinePen();
	//Функция обработчик сообщений отрисовки
	static LRESULT WINAPI PaintProc(HWND hWnd,UINT Msg, WPARAM wparam,LPARAM lparam);
};

#endif