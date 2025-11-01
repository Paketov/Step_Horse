#include <windows.h>
#include "table.h"
#include "main.h"

WORD N,SRow,SColumn;
WORD DurationPause = 100;
HANDLE ThreadCalc = NULL;

void StartCalculate(WORD nn,WORD StartRow,WORD StartColumn);
DWORD WINAPI CalculteAndShowStep(LPVOID Param);
bool SearchMinAnSub(LPBYTE lpMapMinStep,WORD Row,WORD Column,WORD & MinRow,WORD & MinColumn,WORD n = N);
void CreateMap(LPBYTE ArrayMap,WORD n);

void StartCalculate(WORD nn,WORD StartRow,WORD StartColumn)
{
	SRow = StartRow;
	SColumn = StartColumn;
	N = nn;
	ThreadCalc = CreateThread(NULL,NULL,CalculteAndShowStep,NULL,NULL,NULL);
}

void BreakCalculate()
{
	if(ThreadCalc != NULL)
	{
		TerminateThread(ThreadCalc,1);
		ThreadCalc = NULL;
	}
}

void SetSleep(WORD Millesec)
{
   DurationPause = Millesec;
}

//////////////////////////

DWORD WINAPI CalculteAndShowStep(LPVOID Param)
{
	//выделяем массив под ходы
	LPBYTE  MapMinStep = new BYTE[N*N];
	//Заполняем массив значениями
	CreateMap(MapMinStep,N);
	///////////////////////
	WORD CurrentStep = 1;
	WORD C = SColumn,R = SRow;
	WORD Rmin,Cmin;

	MapMinStep[R * N + C] = 0;
	ShowNextStep(R,C,CurrentStep,2);
	while(CurrentStep < (N*N))
	{
		if(SearchMinAnSub(MapMinStep,R,C,Rmin,Cmin,N))
		{
			ShowNextStep(Rmin,Cmin,CurrentStep);
			Sleep(DurationPause);
		}else
		{
			WCHAR TextMessage[200];
			wsprintf(TextMessage,L"Нет дальнейшего решения.\nПоследний ход: %d",(DWORD)CurrentStep);
			MessageBoxW(NULL,TextMessage,NULL,MB_ICONERROR);
			break;
		}
		//Запоминаем что мы уже здесь были
		MapMinStep[Rmin*N + Cmin] = 0;
		//Переходим на ход с минимальным значением
		C = Cmin;
		R = Rmin; 
		CurrentStep++;
	}

	delete[] MapMinStep;
	return 0;
}

bool SearchMinAnSub(LPBYTE lpMapMinStep,WORD Row,WORD Column,WORD & MinRow,WORD & MinColumn,WORD n)
{
	static const char dx[] = {2, 1,-1,-2, -2, -1,  1,  2};
	static const char dy[] = {1, 2, 2, 1, -1, -2, -2, -1};
	short int u,v;
	bool MinFounded = false;
	WORD MinVal = 9;

	for(BYTE k = 0;k < 8;k++)
	{
		u = Row +  dy[k];
		v = Column + dx[k];
		if((v >= 0) &&(u >= 0)  &&  (u < n) &&  (v < n) && (lpMapMinStep[u*n + v] != 0))
		{
			lpMapMinStep[u*n + v]--;
			if(lpMapMinStep[u*n + v] < MinVal)
			{
				MinVal = lpMapMinStep[u*n + v];
				MinRow = u;
				MinColumn = v;
				MinFounded = true;
			}
		}
	}
	return MinFounded;
}

void CreateMap(LPBYTE ArrayMap,WORD n)
{	
	static const BYTE h[][5] = {
		{2,3,4,3,2},
		{3,4,6,4,3},
		{4,6,8,6,4},
		{3,4,6,4,3},
		{2,3,4,3,2}
	};
  
	for(WORD i = 0,k;i < n;i++)
	{
		k = (i < 3)?i:((i <(n - 3))?2:(n - i - 1));
		for(WORD j = 0;j < n;j++)
			ArrayMap[i * n + j] = h[k][(j < 3)?j:((j <(n - 3))?2:(n - j - 1))]; 
	}
}
