#pragma once
#ifndef TRAINEYE_H
#define TRAINEYE_H

#ifndef EYE_H
#include "../Eye/Eye.h"
#endif
#ifndef HEXIMG_H
#include "../HexedImg/HexImg.h"
#endif

#ifndef CTARGAIMAGE_H
#include "../FileIO/CTargaImage.h"
#endif
#ifndef PARSETXT_H
#include "../FileIO/ParseTxt.h"
#endif

const int g_numStackLevels = 3;
const int g_numGaussN = 100;
const int g_numGaussNLarge = 300;
const int g_fnameNumberLen = 5;
const int g_numStampsIn = 10;/*needs to be reset*/

const long g_colorMode = 3L;

#ifndef RENDERPLATE_H
const std::string g_baseDir = "Dat/Sig";
#endif
//const std::string g_keyFile = "keys";
//const std::string g_masterFile = "masterKey";
const std::string g_keySuffix = ".txt";
const std::string g_imgFile = "imgf";
const std::string g_imgFileSuffix = ".tga";

const std::string g_keyOutFile = "lunaOutKey";
const std::string g_sigOutFile = "sigout";
const std::string g_bakOutFile = "bakout";
const std::string g_outSuffix = ".txt";

class TrainEye : public Base {
public:
	TrainEye();
	~TrainEye();
	unsigned char init(
		Img* eyeBaseImg,
		int N_imgs,
		int imgDim,
		float sigToBackgroundRatio,
		float slideSigma /*in R hex dist*/,
		int numRotSmears,
		int numSlideSmears,
		float sigSmearDR,/*in high R hex dist*/
		float sigSmearDAng,
		float imgRHex,
		float RHex,
		float twisted_root_radius,
		float sigma_hexImg
		);
	void release();
	unsigned char run();
protected:
	/*not owned*/
	Img* m_eyeBaseImg;

	/*owned*/
	CTargaImage* m_tgaImg;
	ParseTxt* m_parseTxt_Key;
	ParseTxt* m_parseTxt_Sig;
	ParseTxt* m_parseTxt_Bak;
	Img** m_Imgs;
	int m_N_imgs;


	HexImg* m_hexImg;
	Eye* m_Eye;

	s_rtHexPlate* m_imgHexedPlate;
	s_ConvolHex m_eyeBaseConvolHexMaskVars;
	s_Eye* m_seye;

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



	unsigned char genKeyOutFile();
	unsigned char readInSourceImgs();
	unsigned char runStamp(int stamp_num);

	unsigned char getXsForStamp(int stamp_num, s_datLine* sigOut[], s_datLine* bakOut[]);

	unsigned char genSigSeq(const Img* sigImg, const int N, Img imgs[]);
	unsigned char genBakSeq(const Img* bakImg, const int N, Img imgs[]);
	void releaseImgs(Img imgs[], const int N);
	
	unsigned char genLunaOut(const Img& img, s_datLine* Xs);

	std::string constructFilePath(int fnum);
};
#endif