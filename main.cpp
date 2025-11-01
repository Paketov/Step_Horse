#include <windows.h>
#include "resource.h"
#include "table.h"
#include "main.h"
#include "stephorse.h"
#include "parametrs.h"

WIN_TABLE * ChessBoard;
HINSTANCE AppInst;
HWND MainWindow;

INT_PTR WINAPI  MainWindowProc(HWND hWnd,UINT Msg, WPARAM wparam,LPARAM lparam);
//////////////MapWindowPoints

int WINAPI WinMain(HINSTANCE hApp,HINSTANCE,LPSTR lpCmdLine,int nShowCmd)
{
	InitCommonControls();
	AppInst = hApp;//GetModuleHandle(NULL);
	MainWindow = CreateDialogW(hApp,MAKEINTRESOURCE(IDD_DIALOG1),NULL,MainWindowProc);
	ShowWindow(MainWindow,1);
	UpdateWindow(MainWindow);
	MSG Msg;
	while(GetMessage(&Msg,NULL,NULL,NULL))
	{
		TranslateMessage(&Msg);
		DispatchMessage(&Msg);
		if(Msg.message == WM_KEYDOWN)
			MainWindowProc(Msg.hwnd,Msg.message, Msg.wParam,Msg.lParam);
	}
	return 0;
}


INT_PTR WINAPI MainWindowProc(HWND hWnd,UINT Msg, WPARAM wparam,LPARAM lparam)
{
	static DWORD Flag = 2;
	switch(Msg)
	{
	case WM_INITDIALOG:
		{
			SendMessage(hWnd,WM_SETICON,ICON_SMALL,(WPARAM)LoadIcon(AppInst,(LPCWSTR)IDI_ICON2));
			ChessBoard = new WIN_TABLE(GetDlgItem(hWnd,IDC_STATIC_));
			ChessBoard->SecondDraw =  DrawTableProc;
			ChessBoard->SetBackgroundStyle(COLOR_CELL_NOTEVEN);
			ChessBoard->SetLineStyle(PS_SOLID);
			ChessBoard->DrawFrame(PS_SOLID,1,COLOR_FRAME_TABLE);
			SkipToNewBoard(10,10);
			SetFocus(hWnd);
		}
		break;
	case WM_CLOSE:
		{
			PostQuitMessage(1);
            BreakCalculate();
			ShowNextStep(NULL,NULL,NULL,3);
			delete ChessBoard;
		}
		break;
	case WM_LBUTTONUP:
		if(Flag == 2)
		{
			POINT MouseClicked;
			MouseClicked.y = lparam >> 16;
			MouseClicked.x = lparam & 0xffff;
			WORD ClickColumn,ClickRow;
			if(!GetColumnAndRowClick(ChessBoard,&MouseClicked,&ClickRow,&ClickColumn))
				break;
			ShowWindow(GetDlgItem(MainWindow,IDC_STATIC5),0);
			/////////////////////////////////////////////////////
            ShowCoordStartCell(ClickRow,ClickColumn);
			StartCalculate(ChessBoard->Row,ClickRow,ClickColumn);
			Flag = 0;
		}
		break;
	case WM_KEYDOWN:
		if(13 == wparam)
		{
			if(Flag == 1)
			{
				if(GetEnterRowColumn(NULL))
				{
					WORD NewRowColumn;
					GetEnterRowColumn(&NewRowColumn);
					ShowWindow(GetDlgItem(MainWindow,IDC_EDIT1),0);
					ShowWindow(GetDlgItem(MainWindow,IDC_STATIC_2),0);
					ShowWindow(GetDlgItem(MainWindow,IDC_STATIC5),1);
					SkipToNewBoard(NewRowColumn,NewRowColumn);
					Flag = 2;
				}else
				{
					MessageBox(MainWindow,L"Введите число полей заново.",NULL,MB_OK);
				}
			}else
			{
				WORD Milsec;
				WCHAR EnterString[30];
				GetDlgItemText(MainWindow,IDC_EDIT10,EnterString,30);
				if(*EnterString != 0)
				{
					Milsec = wcstol(EnterString,NULL,10); 
					SetSleep(Milsec);
					SetDlgItemText(MainWindow,IDC_EDIT10,L"");
					SetFocus(MainWindow);
				}
			}
		}
		break;
	case WM_COMMAND:
		switch(wparam)
		{
		case IDC_BUTTON1:
			if((Flag == 0) || (Flag == 2)){
				BreakCalculate();
				ShowWindow(GetDlgItem(hWnd,IDC_EDIT1),1);
				ShowWindow(GetDlgItem(hWnd,IDC_STATIC_2),1);
				ShowWindow(GetDlgItem(MainWindow,IDC_STATIC6),0);
				SetDlgItemTextW(hWnd,IDC_EDIT1,L"");
				Flag = 1;
			}
			break;
		}
		break;
	}
	return 0;
}


void DrawTableProc(WIN_TABLE * lpChessTable,void * Data)
{
	HDC DrawContext = lpChessTable->GetDrawContext();
	HBRUSH BlackCellBrush = CreateSolidBrush(COLOR_CELL_EVEN);
    
	for(int Line = 0;Line < lpChessTable->Row;Line++)
	{
		for(int Column = (Line & 1) ^ 1;Column < lpChessTable->Column;Column+=2)
		{
			RECT CoordCell;
			lpChessTable->GetCoordCells(Line,Column,&CoordCell);
			FillRect(DrawContext,&CoordCell,BlackCellBrush);
		}
	}
	DeleteObject(BlackCellBrush);
}


//Отображает коня на следующей позиции
void ShowNextStep(WORD Row,WORD Column,WORD Step,BYTE Flag)
{
	if(Flag == 2)//Если начинаем заново
	{
		ShowHorseOnRowColumn(ChessBoard,Row,Column,4);
		DrawTrajectoryStep(ChessBoard,Row,Column,Step,1);
	}else if(Flag == 3)//Если прекращаем работу с таблицей
	{
		ShowHorseOnRowColumn(ChessBoard,NULL,NULL,2);//Прекращаем полностью отображать коня
	}else
	{
		ShowHorseOnRowColumn(ChessBoard,Row,Column,3);
		DrawTrajectoryStep(ChessBoard,Row,Column,Step);
	}
	ShowHorseOnRowColumn(ChessBoard,Row,Column);
	InvalidateRect(ChessBoard->GetWindow(),NULL,NULL);
}

//Отображает коня на позиции Row Column
bool ShowHorseOnRowColumn(WIN_TABLE * lpChessTable,WORD Row,WORD Column,BYTE Flag)
{
	RECT CoordCell;
	if(!lpChessTable->GetCoordCells(Row,Column,&CoordCell))
		return false;

	static HANDLE Ico = NULL;
	static HDC LastImage = NULL;
	static HBITMAP SurfaceCopy;
	static WORD lRow, lColumn;


	if(Ico == NULL)
		Ico = LoadImage(AppInst,MAKEINTRESOURCE(IDI_ICON2),IMAGE_ICON,160,160,NULL);
	if(LastImage == NULL)
	{
		LastImage = CreateCompatibleDC(GetDC(lpChessTable->GetWindow()));
		WORD w,h;
		lpChessTable->GetSize(&w,&h);
		SurfaceCopy = CreateCompatibleBitmap(GetDC(lpChessTable->GetWindow()),w,h);
		SelectObject(LastImage,SurfaceCopy);
	}else if((lColumn != (WORD)(-1)) && (Flag != 4))
	{
		lpChessTable->DrawCell(lRow,lColumn,LastImage);
	}

	//Если мы завершаем работу с данной таблицей
	if(Flag == 2)
	{
		DestroyIcon((HICON)Ico);
		DeleteDC(LastImage);
		DeleteObject(SurfaceCopy);
		Ico = NULL;
		LastImage = NULL;
		SurfaceCopy = NULL;
		return true;
	}

	if(Flag != 3)
	{   //Если мы отображаем коня
		lpChessTable->CopyCell(Row,Column,LastImage);

		DrawIconEx(lpChessTable->GetDrawContext(),
			CoordCell.left,
			CoordCell.top,
			(HICON)Ico,
			CoordCell.right - CoordCell.left,
			CoordCell.bottom -  CoordCell.top,
			NULL,
			NULL,
			DI_NORMAL);
		lRow = Row;
		lColumn = Column;

	}else
	{
		lColumn = lRow = (WORD)(-1);
	}

	return true;
}

bool GetColumnAndRowClick(WIN_TABLE * lpChessTable,LPPOINT lpPoint,LPWORD lpRow,LPWORD lpColumn)
{
	MapWindowPoints(MainWindow,lpChessTable->GetWindow(),lpPoint,1);
	return lpChessTable->GetRowColumnOnXY(lpRow,lpColumn,lpPoint);
}

//Отображает траекторию хода коня
bool DrawTrajectoryStep(WIN_TABLE * lpChessTable,WORD nRow,WORD nColumn,WORD Step,BYTE Flag)
{
	static RECT lRect = {0};
	//Если совершаем первый шаг
	if(Flag == 1)
	{
		lpChessTable->GetCoordCells(nRow,nColumn,&lRect);
		return true;
	}

	SelectObject(lpChessTable->GetDrawContext(),GetStockObject(BLACK_PEN));
	MoveToEx(lpChessTable->GetDrawContext(),
		lRect.left + (lRect.right - lRect.left)/2,
		lRect.top + (lRect.bottom  - lRect.top)/2,NULL);
	RECT TempRect;
	lpChessTable->GetCoordCells(nRow,nColumn,&TempRect);
	LineTo(lpChessTable->GetDrawContext(),
		TempRect.left + (TempRect.right - TempRect.left)/2,
		TempRect.top + (TempRect.bottom  - TempRect.top)/2);

	SetBkMode(lpChessTable->GetDrawContext(),TRANSPARENT);
	SetTextColor(lpChessTable->GetDrawContext(),COLOR_STEP_TEXT);
	char StepOut[6] = {0};
	itoa(Step,StepOut,10);
	DrawTextA(lpChessTable->GetDrawContext(),StepOut,strlen(StepOut),&lRect,DT_VCENTER | DT_CENTER | DT_SINGLELINE);
	lRect = TempRect;
}


void SkipToNewBoard(WORD Rows,WORD Columns)
{
	ChessBoard->DeatachOnWindow();
	ChessBoard->Column = Columns;
	ChessBoard->Row = Rows;
	ChessBoard->Redraw((LPVOID)1);
	//Отображаем в окно
	ChessBoard->LinkToWindow();
}


bool GetEnterRowColumn(LPWORD SaveData)
{
	static WORD n = 8;
	if(SaveData == NULL)
	{
		WCHAR EnterString[30];
		GetDlgItemText(MainWindow,IDC_EDIT1,EnterString,30);
		n = wcstol(EnterString,NULL,10); 
		if((n < MIN_BOARD_CELS) || (n > MAX_BOARD_CELS))
			return false;
	}else
	{
		*SaveData = n;
	}
	return true;
}

void ShowStepNotContinue(bool Flag)
{
	ShowWindow(GetDlgItem(MainWindow,IDC_STATIC6),Flag);
}


void ShowCoordStartCell(WORD Row,WORD Column)
{
	ShowWindow(GetDlgItem(MainWindow,IDC_STATIC_A),1);
	WCHAR TextStartCoord[200];
	wsprintf(TextStartCoord,L"Начальная позиция:\nx= %d,y= %d",(DWORD)(Column + 1),(DWORD)(Row + 1));
	SetDlgItemTextW(MainWindow,IDC_STATIC_A,TextStartCoord);
}