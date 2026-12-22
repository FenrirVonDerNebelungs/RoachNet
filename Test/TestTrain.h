#pragma once
#ifndef TESTTRAIN_H
#define TESTTRAIN_H

#ifndef CTARGAIMAGE_H
#include "../FileIO/CTargaImage.h"
#endif
#ifndef EYE_H
#include "../Eye/Eye.h"
#endif
#ifndef RENDERPLATE_H
#include "../Render/RenderPlate.h"
#endif
#ifndef PARSETXT_H
#include "../FileIO/ParseTxt.h"
#endif
#ifndef TRAINEYE_H
#include "../Train/TrainEye.h"
#endif

const std::string g_testTrainImgFile = "testTrainImg";

class TestTrain : public Base{
public:
	TestTrain();
	~TestTrain();

	unsigned char init(
		HexImg* hexImg, 
		Eye* eye, 
		s_Eye* seye, 
		CTargaImage* tgaImg, 
		int N_imgs = 3,
		float sigToBackgroundRatio=1.f, 
		float slideSigma=3.f, 
		int numRotSmears = 3,
		int numSlideSmears=4, 
		float sigSmearDR=0.5f, 
		float sigSmearDAng=0.052f,
		int testStampNum = 2
	);
	void release();
	unsigned char runWrite();
protected:
	/*not owned*/
	CTargaImage* m_tgaImg;
	/*owned*/
	int m_N_imgs;
	Img** m_Imgs;

	int m_imgDim;
	int m_numLunaXs;
	float m_sigToBackgroundRatio;
	/*background extra gen*/
	float m_slideSigma;
	int m_numSlideSmears;
	int m_numRotSmears;
	int m_numTotSmears;/*Slide smears * rot smears */
	s_gaussianInt m_gaussDxyBak;
	/*signal extra gen*/
	float m_sigSmearDR;
	float m_sigSmearDAng;
	int m_numTotSigSmears;
	int m_numSigOut;
	int m_numBakOut;
	s_gaussianInt m_gaussDxySig;
	s_gaussianInt m_gaussDAngSig;

	int m_testStampNum;

	unsigned char readInSourceImgs();
	std::string constructFilePath(int fnum);

	unsigned char genSigSeq(const Img* sigImg, const int N, Img imgs[]);
	unsigned char genBakSeq(const Img* bakImg, const int N, Img imgs[]);
	void releaseImgs(Img imgs[], const int N);

	unsigned char testSeq(int stamp_num);
	unsigned char writeImgs(Img imgs[], const  int N, std::string& imgnameMod);
};

#endif