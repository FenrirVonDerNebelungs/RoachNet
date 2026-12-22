#pragma once
#ifndef TRAIN_H
#define TRAIN_H

#ifndef TRAINEYE_H
#include "TrainEye.h"
#endif

class Train : public Base {
public:
	Train();
	~Train();

	unsigned char init(
		int N_imgs=2,//20,
		float sigToBackgroundRatio=1.f,
		float slideSigma=4.f /*in R hex dist*/,
		int numRotSmears=10.f,
		int numSlideSmears=10.f,
		float sigSmearDR=0.5f,/*in high R hex dist*/
		float sigSmearDAng=0.052,
		float imgRHex=4.f,
		float RHex=2.f,
		float twisted_root_radius=3.f,
		float sigma_hexImg=1.f
	);
	unsigned int run();
	void release();
	

protected:
	/*owned*/
	CTargaImage* m_tgaImg;
	Img* m_eyeBaseImg;
	TrainEye* m_trainEye;

	unsigned char readInSourceImg();
};

#endif