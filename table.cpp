#include "table.h"

////////////////Методы////////////////


bool WIN_TABLE::GetCoordCells(WORD _Row,WORD _Column,LPRECT Rect)
{
	if((_Row >= Row) || (_Column >= Column))
		return false;
	float WidthCels = (float)w/Column,HeightCels = (float)h/Row;
	Rect->left  =	x + (LONG)(WidthCels * ((float)_Column));
	Rect->top	=	y + (LONG)(HeightCels * ((float)_Row));
	Rect->right =	x + (LONG)(WidthCels * (float)(_Column + 1));
	Rect->bottom =  y + (LONG)(HeightCels * (float)(_Row + 1));
	return true;
}

bool WIN_TABLE::GetRowColumnOnXY(LPWORD lpRow,LPWORD lpColumn,LPPOINT lpPoint)
{
	if(((DWORD)lpPoint->x > (w + x)) || ((DWORD)lpPoint->y > (h + y)))
		return false;
	float WidthCels = w/(float)Column,HeightCels = h/(float)Row;
	*lpColumn = (WORD)((lpPoint->x - x) / WidthCels);
	*lpRow = (WORD)((lpPoint->y - y) / HeightCels);
	return true;
}

void WIN_TABLE::SetLineStyle(int Style,int Width,COLORREF Color)
{ 
	if(TypeLine.LinePen != NULL)
		DeleteObject(TypeLine.LinePen);
	TypeLine.LinePen =  CreatePen(TypeLine.Style = Style,TypeLine.Width = Width,TypeLine.LineColor = Color);
}

void WIN_TABLE::DrawFrame(int Style,int Width,COLORREF Color)
{
	if(TypeBackground.FramePen != NULL)
		DeleteObject(TypeBackground.FramePen);
	if(Width != 0)
	{
		TypeBackground.FramePen =  CreatePen(TypeBackground.FrameStyle = Style,Width + 1,TypeBackground.FrameColor = Color);
		TypeBackground.FrameWidth = Width;
	}else
		TypeBackground.FramePen = NULL;
}

void WIN_TABLE::LinkToWindow()
{
	if(OrigWinProc == NULL)
	{
		//Добавляем функцию обработчик в цепочку
		OrigWinProc = (WNDPROC)SetWindowLong(Win,GWL_WNDPROC,(LONG)PaintProc);
		//Добавляем указатель на данный объект окну
		SetWindowLongPtr(Win,GWLP_USERDATA,(LONG_PTR)this);
	}
}

void WIN_TABLE::DeatachOnWindow()
{
	if(OrigWinProc != NULL)
	{
		SetWindowLong(Win,GWL_WNDPROC,(LONG)OrigWinProc);
		OrigWinProc = NULL;
	}
}

void WIN_TABLE::Init()
{
	SecondDraw = NULL; 
	OrigWinProc = NULL;
	BackgroundBitmap = NULL;
	TypeLine.LinePen = NULL;
	VirtContext = NULL;
	TypeBackground.BrushBackground = NULL;
}



void WIN_TABLE::SetBackgroundStyle(COLORREF Color,BYTE Type,void * Fill)
{
	TypeBackground.BkColor = Color;
	if((TypeBackground.BrushBackground  != NULL) && (TypeBackground.BackgroundType != BT_BITMAP))
		DeleteObject(TypeBackground.BrushBackground);
	switch(Type)
	{
	case BT_SOLID:
		TypeBackground.BrushBackground = CreateSolidBrush(Color);
		TypeBackground.BkColor = Color;
		TypeBackground.BackgroundType = BT_SOLID;
		break;
	case BT_HATCH:
		TypeBackground.BrushBackground = CreateHatchBrush(*(int*)Fill,Color);
		TypeBackground.BkColor = ((DWORD*)Fill)[1];
		TypeBackground.BackgroundType = BT_HATCH;
		break;
	case BT_PATTERN:
		TypeBackground.BrushBackground = CreatePatternBrush(*(HBITMAP*)Fill);
		TypeBackground.BackgroundType = BT_PATTERN;
		break;
	case BT_BITMAP:
		TypeBackground.BrushBackground = *(HBRUSH*)Fill;
		TypeBackground.BackgroundType = BT_BITMAP;
		break;
	}
}

void WIN_TABLE::InitContext()
{
	VirtContext = CreateCompatibleDC(GetDC(Win));
}

void WIN_TABLE::SetSize(WORD nw,WORD nh)
{
	if(BackgroundBitmap != NULL)
		DeleteObject(BackgroundBitmap);
	BackgroundBitmap = CreateCompatibleBitmap(GetDC(Win),w = nw,h = nh);    
}

void WIN_TABLE::GetSize(LPWORD cw,LPWORD ch)
{
	*cw = w;
	*ch = h;
}

void WIN_TABLE::DeleteLinePen()
{
	if(TypeLine.LinePen != NULL)
	{
		DeleteObject(TypeLine.LinePen);
		TypeLine.LinePen = NULL;
	}
}


HWND WIN_TABLE::GetWindow()
{
	return Win;
}
HDC WIN_TABLE::GetDrawContext()
{
	return VirtContext;
}


bool WIN_TABLE::DrawCell(WORD _Row,WORD _Column,HDC SrcDC,LPPOINT XYCopyDC)
{
	RECT TempRect;
	if(!GetCoordCells(_Row,_Column,&TempRect))
		return false;
	BitBlt(
		VirtContext,
		TempRect.left,
		TempRect.top,
		TempRect.right - TempRect.left,
		TempRect.bottom - TempRect.top,
		SrcDC,
		(XYCopyDC)?XYCopyDC->x:0,
		(XYCopyDC)?XYCopyDC->y:0,
		SRCCOPY
		);
	return true;
}

bool WIN_TABLE::CopyCell(WORD _Row,WORD _Column,HDC DestDC,LPPOINT XYCopyDC)
{
	RECT TempRect;
	if(!GetCoordCells(_Row,_Column,&TempRect))
		return false;
	BitBlt(
		DestDC,
		(XYCopyDC)?XYCopyDC->x:0,
		(XYCopyDC)?XYCopyDC->y:0,
		TempRect.right - TempRect.left,
		TempRect.bottom - TempRect.top,
		VirtContext,
		TempRect.left,
		TempRect.top,
		SRCCOPY
		);
	return true;
}


bool WIN_TABLE::GetParametr(WORD Param,LPVOID RetData)
{
	switch(Param)
	{
	case PAR_BAGCOLOR:
		*(COLORREF*)RetData = TypeBackground.BkColor;
		break;
	case PAR_FRAMECOLOR:
		*(COLORREF*)RetData = TypeBackground.FrameColor;
		break;
	case PAR_LINECOLOR:
		*(COLORREF*)RetData = TypeLine.LineColor;
		break;
	case PAR_FRAMEWIDTH:
		*(int*)RetData = TypeBackground.FrameWidth;
		break;
	case PAR_LINEWIDTH:
		*(int*)RetData = TypeLine.Width;
		break;
	case PAR_LINESTYLE:
		*(int*)RetData = TypeLine.Style;
		break;
	case PAR_FRAMEENABLE:
		*(bool*)RetData = (TypeBackground.FramePen != NULL);
		break;
	case PAR_TYPEBACKGR:
		*(BYTE*)RetData = TypeBackground.BackgroundType;
		break;
	case PAR_FRAMESTYLE:
		*(int*)RetData = TypeBackground.FrameStyle;
		break;
	default:
		return false;
	}
	return true;
}

void WIN_TABLE::Redraw(void * DrawData)
{
	//Отобразили битмап в контекст
	SelectObject(VirtContext,BackgroundBitmap);
	//Выбрали кисть для зарисовки

	SelectObject(VirtContext,TypeBackground.BrushBackground);

	if(TypeBackground.BackgroundType == BT_HATCH)
	{
		int LastBkMode;
		if(TypeBackground.BkColor & 0x80000000)
		{
			LastBkMode = SetBkMode(VirtContext,TRANSPARENT);
			Rectangle(VirtContext,-1,-1,w + 1,h + 1);
		}else
		{ 
			LastBkMode = SetBkMode(VirtContext,OPAQUE);
			COLORREF LastColorBk = (int)SetBkColor(VirtContext,TypeBackground.BkColor);
			Rectangle(VirtContext,-1,-1,w + 1,h + 1);
			SetBkColor(VirtContext,LastColorBk);
		}
		SetBkMode(VirtContext,LastBkMode);
	}else if(TypeBackground.BackgroundType == BT_SOLID)
	{
		//Зарисовали его
		Rectangle(VirtContext,-1,-1,w + 1,h + 1);
	}
	//////////////
	//Рисуем линии
	/////////////
	////Определяем шаг рисования линии
	float StepRow = (float)h / Row , StepColumn = (float)w / Column;
	////Создаём перо с определёнными параметрами
	if(TypeLine.LinePen != NULL)
	{
		SelectObject(VirtContext,TypeLine.LinePen);
		//Рисуем вертикальные линии
		for(WORD i = 1; i < Row;i++)
		{
			MoveToEx(VirtContext, 0, (WORD)(StepRow * i), NULL); 
			LineTo(VirtContext, w, (WORD)(StepRow * i));
		}
		//Рисуем горизонтальные линии
		for(WORD i = 1; i <  Column;i++)
		{
			MoveToEx(VirtContext, (WORD)(i * StepColumn), 0, NULL); 
			LineTo(VirtContext, (WORD)(i * StepColumn), h);
		}
	}
	//Зарисовка рамки 
	if(TypeBackground.FramePen != NULL)
	{
		SelectObject(VirtContext,TypeBackground.FramePen);
		SelectObject(VirtContext,GetStockObject(NULL_BRUSH));
		int TempFrameWidth = TypeBackground.FrameWidth / 2;
		Rectangle(VirtContext,TempFrameWidth,TempFrameWidth,w - TempFrameWidth,h - TempFrameWidth);
	}

	if(SecondDraw != NULL)
		SecondDraw(this,DrawData);
	InvalidateRect(Win,NULL,FALSE);
}

LRESULT WINAPI WIN_TABLE::PaintProc(HWND hWnd,UINT Msg, WPARAM wparam,LPARAM lparam)
{
	//Получаем указатель на наш объект
	WIN_TABLE * PtrThisObject = (WIN_TABLE*)GetWindowLongPtr(hWnd,GWLP_USERDATA);
	switch(Msg)
	{		
	case WM_PAINT:
		{
			//Если нужно отрисовать
			PAINTSTRUCT ps;
			HDC hDrawWin = BeginPaint(hWnd,&ps);
			BitBlt(
				hDrawWin,
				PtrThisObject->x,
				PtrThisObject->y,
				PtrThisObject->w,
				PtrThisObject->h,
				PtrThisObject->VirtContext,
				0,
				0,
				SRCCOPY
				);
			EndPaint(hWnd,&ps);
		}
		break;
	}

	return CallWindowProc(PtrThisObject->OrigWinProc,hWnd,Msg,wparam,lparam);
}

