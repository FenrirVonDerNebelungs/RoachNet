#include "Train.h"
Train::Train() :
	m_tgaImg(NULL),
	m_eyeBaseImg(NULL),
	m_trainEye(NULL)
{
	;
}
Train::~Train() {
	;
}
unsigned char Train::init(
	int N_imgs,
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
) {
	m_tgaImg = new CTargaImage;
	m_tgaImg->Init();
	m_eyeBaseImg = new Img;
	if(Err(readInSourceImg())) {/*inits eyebaseimg*/
		return ECODE_FAIL;
	}
	int imgDim = (m_eyeBaseImg->getHeight() < m_eyeBaseImg->getWidth()) ? m_eyeBaseImg->getHeight() : m_eyeBaseImg->getWidth();
	m_trainEye = new TrainEye;
	return m_trainEye->init(
		m_eyeBaseImg,
		N_imgs,
		imgDim,
		sigToBackgroundRatio,
		slideSigma /*in R hex dist*/,
		numRotSmears,
		numSlideSmears,
		sigSmearDR,/*in high R hex dist*/
		sigSmearDAng,
		imgRHex,
		RHex,
		twisted_root_radius,
		sigma_hexImg
	);
}
void Train::release() {
	if (m_trainEye != NULL) {
		m_trainEye->release();
		delete m_trainEye;
		m_trainEye = NULL;
	}
	if (m_eyeBaseImg != NULL) {
		m_eyeBaseImg->release();
		delete m_eyeBaseImg;
		m_eyeBaseImg = NULL;
	}
	if (m_tgaImg != NULL) {
		m_tgaImg->Release();
		delete m_tgaImg;
		m_tgaImg = NULL;
	}
}
unsigned int Train::run() {
	if (Err(m_trainEye->run())) {
		return ECODE_FAIL;
	}
	return ECODE_OK;
}

unsigned char Train::readInSourceImg() {
	std::string filePath = "Dat/inimgf.tga";
	unsigned char isOpen = m_tgaImg->Open(filePath.c_str());
	if (Err(isOpen)) {
		std::cout << "\n could not open " << filePath << " \n";
		return ECODE_ABORT;
	}
	unsigned char* imgData = m_tgaImg->GetImage();
	long img_width = (long)m_tgaImg->GetWidth();
	long img_height = (long)m_tgaImg->GetHeight();
	long color_mode = (long)m_tgaImg->GetColorMode();
	if (Err(m_eyeBaseImg->init(imgData, img_width, img_height, color_mode)))
		return ECODE_FAIL;
	m_tgaImg->Close();
	return ECODE_OK;
}