#include "TestTrain.h"

TestTrain::TestTrain() {
	m_tgaImg = NULL;
	m_N_imgs = 0;
	m_Imgs = NULL;
	m_imgDim = 0;
	m_numLunaXs = 0;
	m_sigToBackgroundRatio = 0.f;
	m_slideSigma = 0.f;
	m_numSlideSmears = 0;
	m_numRotSmears = 0;
	m_numTotSmears = 0;
	m_sigSmearDR = 0.f;
	n_gaussianInt::clear(m_gaussDxyBak);
	m_sigSmearDAng = 0.f;

	m_numTotSigSmears = 0;
	m_numSigOut = 0;
	m_numBakOut = 0;
	n_gaussianInt::clear(m_gaussDxySig);
	n_gaussianInt::clear(m_gaussDAngSig);

	m_testStampNum = 0;
}
TestTrain::~TestTrain() {
	;
}
unsigned char TestTrain::init(
	HexImg* hexImg, 
	Eye* eye, 
	s_Eye* seye, 
	CTargaImage* tgaImg, 
	int N_imgs,
	float sigToBackgroundRatio,
	float slideSigma,
	int numRotSmears,
	int numSlideSmears,
	float sigSmearDR,
	float sigSmearDAng,
	int testStampNum
	) {
	m_tgaImg = tgaImg;
	m_testStampNum = testStampNum;

	m_N_imgs = N_imgs;
	m_Imgs = new Img * [m_N_imgs];
	for (int i = 0; i < m_N_imgs; i++) {
		m_Imgs[i] = new Img;
	}

	/* fix this debug */
	float imgDimf = (hexImg->getMaxWidth() > hexImg->getMaxHeight()) ? hexImg->getMaxWidth() : hexImg->getMaxHeight();
	m_imgDim = (int)ceilf(imgDimf);
	m_numLunaXs = eye->getNLinkedBaseOs();
	m_sigToBackgroundRatio = sigToBackgroundRatio;
	m_slideSigma = slideSigma * eye->getR();
	m_numSlideSmears = numSlideSmears;
	m_numRotSmears = numRotSmears;
	m_numTotSmears = m_numSlideSmears * m_numRotSmears;
	int imgQuaterDim = m_imgDim / 4;
	n_gaussianInt::init(m_gaussDxyBak, m_slideSigma, (float)(imgQuaterDim - 1.f), g_numGaussNLarge);
	m_sigSmearDR = sigSmearDR * hexImg->getRhex();
	m_sigSmearDAng = sigSmearDAng;
	float aprox_numSigSmears = sigToBackgroundRatio * (float)m_numTotSmears;
	m_numTotSigSmears = (int)ceilf(aprox_numSigSmears);
	float sig_gauss_halfwidth = 3.f * m_sigSmearDR;
	if (sig_gauss_halfwidth > (float)(imgQuaterDim - 1.f))
		return ECODE_ABORT;
	n_gaussianInt::init(m_gaussDxySig, m_sigSmearDR, sig_gauss_halfwidth, g_numGaussN);
	n_gaussianInt::init(m_gaussDAngSig, m_sigSmearDAng, 0.f, g_numGaussN);
	m_numSigOut = (m_numTotSigSmears * m_N_imgs) * (m_N_imgs - 1);
	m_numBakOut = (m_numTotSmears * m_N_imgs) * m_N_imgs;

	Math::GaussianNumInt(m_gaussDxyBak);
	Math::GaussianNumInt(m_gaussDxySig);
	Math::GaussianNumInt(m_gaussDAngSig);

	return ECODE_OK;
}
void TestTrain::release() {
	n_gaussianInt::release(m_gaussDAngSig);
	n_gaussianInt::release(m_gaussDxySig);

	n_gaussianInt::release(m_gaussDxyBak);


	if (m_Imgs != NULL) {
		for (int i = 0; i < m_N_imgs; i++) {
			if (m_Imgs[i] != NULL) {
				m_Imgs[i]->release();
				delete m_Imgs[i];
				m_Imgs[i] = NULL;
			}
		}
		delete[] m_Imgs;
		m_Imgs = NULL;
	}
}
unsigned char TestTrain::runWrite() {
	if (Err(readInSourceImgs()))
		return ECODE_FAIL;
	if (Err(testSeq(m_testStampNum)))
		return ECODE_FAIL;
	return ECODE_OK;
}
unsigned char TestTrain::readInSourceImgs() {
	for (int i = 0; i < m_N_imgs; i++) {
		std::string filePath = constructFilePath(i);
		unsigned char isOpen = m_tgaImg->Open(filePath.c_str());
		if (Err(isOpen)) {
			std::cout << "\n could not open " << filePath << " \n";
			return ECODE_ABORT;
		}
		unsigned char* imgData = m_tgaImg->GetImage();
		long img_width = (long)m_tgaImg->GetWidth();
		long img_height = (long)m_tgaImg->GetHeight();
		long color_mode = (long)m_tgaImg->GetColorMode();
		if (Err(m_Imgs[i]->init(imgData, img_width, img_height, color_mode)))
			return ECODE_FAIL;
		m_tgaImg->Close();
	}
	return ECODE_OK;
}
std::string TestTrain::constructFilePath(int fnum) {
	std::string filePath = g_baseDir + "/" + g_imgFile;
	std::string intStr;
	n_ParseTxt::intToFixedLenStr(fnum, g_fnameNumberLen, intStr);
	filePath += intStr;
	filePath += g_imgFileSuffix;
	return filePath;
}
unsigned char TestTrain::genSigSeq(const Img* sigImg, const int N, Img imgs[]) {
	if (N < 1)
		return ECODE_FAIL;
	s_2pt* offsets = new s_2pt[N];
	s_2pt center = { 0.f, 0.f };
	float* dAngs = new float[N];
	for (int i = 0; i < N; i++) {
		offsets[i] = Math::randGaus2D(center, m_gaussDxySig);
		dAngs[i] = Math::randGausJitterAng(m_gaussDAngSig, 0.f);
		imgs[i].init(*sigImg);
	}
	for (int i = 0; i < N; i++) {
		imgs[i].rotate(dAngs[i]);
		imgs[i].translate(offsets[i]);
	}
	delete[] dAngs;
	delete[] offsets;
	return ECODE_OK;
}
unsigned char TestTrain::genBakSeq(const Img* bakImg, const int N, Img imgs[]) {
	if (N < 1)
		return ECODE_FAIL;
	s_2pt* offsets = new s_2pt[N];
	s_2pt center = { 0.f, 0.f };
	float* dAngs = new float[N];
	for (int i = 0; i < N; i++) {
		offsets[i] = Math::randGaus2D(center, m_gaussDxyBak);
		dAngs[i] = Math::randAng();
		imgs[i].init(*bakImg);
	}
	for (int i = 0; i < N; i++) {
		imgs[i].rotate(dAngs[i]);
		imgs[i].translate(offsets[i]);
	}
	delete[] dAngs;
	delete[] offsets;
	return ECODE_OK;
}
void TestTrain::releaseImgs(Img imgs[], const int N) {
	for (int i = 0; i < N; i++) {
		imgs[i].release();
	}
}
unsigned char TestTrain::testSeq(int stamp_num) {
	Img* bakImgs = new Img[m_numTotSmears];
	Img* sigImgs = new Img[m_numTotSigSmears];


	genSigSeq(m_Imgs[stamp_num], m_numTotSigSmears, sigImgs);
	genBakSeq(m_Imgs[stamp_num], m_numTotSmears, bakImgs);
	std::string imgNameSig(g_testTrainImgFile + "_sig");
	std::string imgNameBak(g_testTrainImgFile + "_bak");

	writeImgs(sigImgs, m_numTotSigSmears, imgNameSig);
	writeImgs(bakImgs, m_numTotSmears, imgNameBak);

	releaseImgs(sigImgs, m_numTotSigSmears);
	releaseImgs(bakImgs, m_numTotSmears);
	delete[] sigImgs;
	delete[] bakImgs;
	return ECODE_OK;
}
unsigned char TestTrain::writeImgs(Img imgs[], const  int N, std::string& imgnameMod) {
	for (int i = 0; i < N; i++) {
		char fname[64];
		sprintf_s(fname, "Dat/%s_%d.tga", imgnameMod.c_str(), i);
		m_tgaImg->Release();
		m_tgaImg->Init(imgs[i].getImg(), (unsigned short)imgs[i].getWidth(), (unsigned short)imgs[i].getHeight(), false, IMAGE_RGB);
		m_tgaImg->Write(fname);
	}
	return ECODE_OK;
}