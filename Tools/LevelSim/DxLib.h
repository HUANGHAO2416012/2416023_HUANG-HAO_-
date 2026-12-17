// 構文チェック専用の DxLib 代用ヘッダ（実際の DxLib のシグネチャに合わせている）
#pragma once
#include <cstdio>
#include <cstddef>
template <std::size_t N, typename... A> int sprintf_s(char (&buf)[N], const char* fmt, A... a) { return std::snprintf(buf, N, fmt, a...); }
typedef long long LONGLONG;
typedef void* HINSTANCE; typedef char* LPSTR;
#define WINAPI
#define _In_
#define _In_opt_
#define TRUE 1
#define FALSE 0
#ifndef NULL
#define NULL 0
int SetChangeScreenModeGraphicsSystemResetFlag(int);
#endif
#define MB_OK 0
struct VECTOR { float x, y, z; };
struct COLOR_U8 { unsigned char b, g, r, a; };
struct COLOR_F { float r, g, b, a; };
struct VERTEX3D { VECTOR pos; VECTOR norm; COLOR_U8 dif; COLOR_U8 spc; float u, v; float su, sv; };
#define DX_PI_F 3.14159265f
enum { DX_BLENDMODE_NOBLEND, DX_BLENDMODE_ALPHA, DX_BLENDMODE_ADD, DX_SCREEN_BACK=-2,
 DX_PLAYTYPE_BACK=1, DX_PLAYTYPE_LOOP=3, DX_TEXADDRESS_WRAP=1, DX_FONTTYPE_ANTIALIASING_4X4=0x13, DX_CHARSET_DEFAULT=0,
 DX_INPUT_PAD1=1, DX_FSRESOLUTIONMODE_DESKTOP=0, DX_FSSCALINGMODE_BILINEAR=0, MOUSE_INPUT_LOG_DOWN=0, MOUSE_INPUT_LOG_UP=1 };
enum { PAD_INPUT_DOWN=1, PAD_INPUT_LEFT=2, PAD_INPUT_RIGHT=4, PAD_INPUT_UP=8, PAD_INPUT_A=16, PAD_INPUT_B=32, PAD_INPUT_C=64,
 PAD_INPUT_L=1024, PAD_INPUT_START=2048 };
enum { MOUSE_INPUT_LEFT=1, MOUSE_INPUT_RIGHT=2 };
enum { KEY_INPUT_ESCAPE, KEY_INPUT_SPACE, KEY_INPUT_RETURN, KEY_INPUT_UP, KEY_INPUT_DOWN, KEY_INPUT_LEFT, KEY_INPUT_RIGHT,
 KEY_INPUT_W, KEY_INPUT_A, KEY_INPUT_S, KEY_INPUT_D, KEY_INPUT_R, KEY_INPUT_Z };
VECTOR VGet(float x, float y, float z); VECTOR VAdd(VECTOR a, VECTOR b); VECTOR VSub(VECTOR a, VECTOR b);
VECTOR VScale(VECTOR a, float s); float VDot(VECTOR a, VECTOR b); float VSize(VECTOR a);
unsigned int GetColor(int r, int g, int b); COLOR_U8 GetColorU8(int r, int g, int b, int a);
int ChangeWindowMode(int); int SetGraphMode(int,int,int,int RefreshRate=60); int DxLib_Init(); int DxLib_End();
int SetFullScreenResolutionMode(int); int SetFullScreenScalingMode(int, int SubPixel=0);
int SetMouseDispFlag(int); int SetFontSize(int); int SetDrawScreen(int); int ProcessMessage(); int ScreenFlip(); int ClearDrawScreen(void* ClearRect=0);
LONGLONG GetNowHiPerformanceCount(int UseRDTSCFlag=0);
int MessageBox(void*, const char*, const char*, int); void OutputDebugStringA(const char*);
int LoadGraph(const char*, int NotUse3DFlag=0); int DeleteGraph(int, int LogOutFlag=0); int GetGraphSize(int, int*, int*);
int DrawBox(int,int,int,int,unsigned int,int); int DrawLine(int,int,int,int,unsigned int,int Thickness=1);
int DrawLineAA(float,float,float,float,unsigned int,float Thickness=1.0f);
int DrawTriangleAA(float,float,float,float,float,float,unsigned int,int,float LineThickness=1.0f);
int DrawCircle(int,int,int,unsigned int,int FillFlag=1,int LineThickness=1);
int DrawCircleAA(float,float,float,int,unsigned int,int FillFlag=1,float LineThickness=1.0f);
int DrawExtendGraph(int,int,int,int,int,int); int DrawString(int,int,const char*,unsigned int,unsigned int EdgeColor=0);
int CreateFontToHandle(const char*,int,int,int FontType=-1,int CharSet=-1,int EdgeSize=-1,int Italic=0,int Handle=-1);
int DrawStringToHandle(int,int,const char*,unsigned int,int,unsigned int EdgeColor=0,int VerticalFlag=0);
int GetDrawStringWidthToHandle(const char*,int,int,int VerticalFlag=0);
int SetDrawBlendMode(int,int); int SetDrawBright(int,int,int);
int GetMouseInput(); int GetMousePoint(int*,int*); int GetMouseInputLog2(int*,int*,int*,int*,int LogDelete=1);
int CheckHitKey(int); int GetJoypadInputState(int); int GetJoypadAnalogInput(int*,int*,int); int GetJoypadNum();
int GetRand(int);
int LoadSoundMem(const char*,int BufferNum=3,int UnionHandle=-1); int PlaySoundMem(int,int,int TopPositionFlag=1);
int StopSoundMem(int); int ChangeVolumeSoundMem(int,int); int SetFrequencySoundMem(int,int);
int GetFrequencySoundMem(int); int ResetFrequencySoundMem(int);
int SetUseZBuffer3D(int); int SetWriteZBuffer3D(int); int ClearDrawScreenZBuffer(void* ClearRect=0);
int SetCameraNearFar(float,float); int SetupCamera_Perspective(float); int SetCameraPositionAndTarget_UpVecY(VECTOR,VECTOR);
int SetFogEnable(int); int SetFogColor(int,int,int); int SetFogStartEnd(float,float);
int SetTextureAddressMode(int,int Stage=-1); int SetUseLighting(int);
int DrawLine3D(VECTOR,VECTOR,unsigned int); int DrawTriangle3D(VECTOR,VECTOR,VECTOR,unsigned int,int);
int DrawCube3D(VECTOR,VECTOR,unsigned int,unsigned int,int); int DrawSphere3D(VECTOR,float,int,unsigned int,unsigned int,int);
int DrawCapsule3D(VECTOR,VECTOR,float,int,unsigned int,unsigned int,int);
int DrawBillboard3D(VECTOR,float,float,float,float,int,int,int ReverseXFlag=0,int ReverseYFlag=0);
int DrawPolygon3D(const VERTEX3D*,int,int,int);
int DrawCone3D(VECTOR,VECTOR,float,int,unsigned int,unsigned int,int);
int SetLightDirection(VECTOR); int SetGlobalAmbientLight(COLOR_F); COLOR_F GetColorF(float,float,float,float);
int GetNowCount(int UseRDTSCFlag=0);
int SetCameraScreenCenter(float,float);
int SetMainWindowText(const char*); int GetDefaultState(int*,int*,int*,int* RefreshRate=0); int SetWindowSizeExtendRate(double,double ExRateY=-1.0);
int SetChangeScreenModeGraphicsSystemResetFlag(int);
