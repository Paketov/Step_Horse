#ifndef __MAIN_H__
#define __MAIN_H__

bool ShowHorseOnRowColumn(WIN_TABLE * lpChessTable,WORD Row,WORD Column,BYTE Flag = 1);
bool GetColumnAndRowClick(WIN_TABLE * lpChessTable,LPPOINT lpPoint,LPWORD lpColumn,LPWORD lpRow);
void DrawTableProc(WIN_TABLE * lpChessTable,void * Data);
void ShowNextStep(WORD Row,WORD Column,WORD Step,BYTE Flag = NULL);
void SkipToNewBoard(WORD Rows,WORD Columns);
bool GetEnterRowColumn(LPWORD SaveData);
void ShowStepNotContinue(bool Flag = NULL);
bool DrawTrajectoryStep(WIN_TABLE * lpChessTable,WORD nRow,WORD nColumn,WORD Step,BYTE Flag = NULL);
void ShowCoordStartCell(WORD Row,WORD Column);
#endif