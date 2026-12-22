#include "TestLuna.h"

TestLuna::TestLuna() : m_luna_i(0), m_imgslunaPrints(NULL), m_imgslunaPlates(NULL), m_imgLunaPlateDummy(NULL) {
	m_seye = NULL;
	m_selCore = NULL;
	m_selTwistedPlate = NULL;
	m_lunaPlates = NULL;
	m_tgaImgOut = NULL;
	m_renderPlateLo = NULL;
	m_renderPlate = NULL;
}

unsigned char TestLuna::init(s_Eye* seye, CTargaImage* tgaImgOut, int luna_i) {
	m_seye = seye;
	m_selCore = m_seye->eyeCores[0];
	m_selTwistedPlate = m_selCore->twistedPlate;
	m_lunaPlates = m_selCore->lunaPlates;
	m_tgaImgOut = tgaImgOut;
	m_luna_i = luna_i;
	m_renderPlateLo = new RenderPlate;
	m_renderPlate = new RenderPlate;
	
	m_renderPlateLo->init(m_selTwistedPlate->Rhex, true);
	s_rgb grid_col = { 0xff, 0x00, 0x00 };
	m_renderPlateLo->setGridCol(grid_col);
	m_renderPlateLo->setGridOverlay(true);
	s_rgb hanging_col = { 0x00, 0xff, 0x00 };
	m_renderPlateLo->setHangingCol(hanging_col);

	s_HexPlate* selLunaPlate = (m_lunaPlates->get(m_luna_i));
	m_renderPlate->init(selLunaPlate->Rhex, false);/*luna hexes do not have dv*/
	m_renderPlate->setGridOverlay(false);

	m_imgslunaPrints = new Img * [6];
	m_imgslunaPlates = new Img * [6];	
	for (int i = 0; i < 6; i++) {
		m_imgslunaPrints[i] = new Img;
		m_imgslunaPlates[i] = new Img;
	}
	m_imgLunaPlateDummy = new Img;
	return ECODE_OK;
}
void TestLuna::release() {
	if (m_imgLunaPlateDummy != NULL) {
		m_imgLunaPlateDummy->release();
		delete m_imgLunaPlateDummy;
		m_imgLunaPlateDummy = NULL;
	}
	if (m_imgslunaPlates != NULL) {
		for (int i = 0; i < 6; i++) {
			if (m_imgslunaPlates[i] != NULL) {
				m_imgslunaPlates[i]->release();
				delete m_imgslunaPlates[i];
			}
			m_imgslunaPlates[i] = NULL;
		}
		delete[] m_imgslunaPlates;
	}
	m_imgslunaPlates = NULL;
	if (m_imgslunaPrints != NULL) {
		for (int i = 0; i < 6; i++) {
			if (m_imgslunaPrints[i] != NULL) {
				m_imgslunaPrints[i]->release();
				delete m_imgslunaPrints[i];
			}
			m_imgslunaPrints[i] = NULL;
		}
		delete[] m_imgslunaPrints;
	}
	m_imgslunaPrints = NULL;

	if (m_renderPlateLo != NULL) {
		m_renderPlateLo->release();
		delete m_renderPlateLo;
		m_renderPlateLo = NULL;
	}
	if (m_renderPlate != NULL) {
		m_renderPlate->release();
		delete m_renderPlate;
		m_renderPlate = NULL;
	}
	m_seye = NULL;
	m_selCore = NULL;
	m_selTwistedPlate = NULL;
	m_lunaPlates = NULL;
	m_tgaImgOut = NULL;
}
unsigned char TestLuna::runWrite() {
	if (Err(fixRGBColors()))
		return ECODE_FAIL;
	s_HexPlate* testLunaPlate = m_lunaPlates->get(0);
	s_Hex* debug0_test_hex = testLunaPlate->get(0);
	if (Err(genLunaPrints(m_imgslunaPrints)))
		return ECODE_FAIL;
	s_HexPlate* alunaPlate = m_lunaPlates->get(0);
	/*debug*/
	s_Hex* debug_test_hex = alunaPlate->get(0);
	if(Err(m_imgLunaPlateDummy->init(alunaPlate->width, alunaPlate->height)))
		return ECODE_FAIL;
	if (Err(fixLunaLocs(m_imgLunaPlateDummy)))
		return ECODE_FAIL;
	
	if (Err(genLunaPlates(m_imgslunaPlates)))
		return ECODE_FAIL;
	if (Err(writeImages(m_imgslunaPrints, m_imgslunaPlates)))
		return ECODE_FAIL;
	return ECODE_OK;
}
unsigned char TestLuna::fixRGBColors() {
	for (long i_hex = 0; i_hex < m_selTwistedPlate->N; i_hex++) {
		s_Hex* cur_hex = m_selTwistedPlate->get(i_hex);
		float cur_val = cur_hex->o;
		float scaled_val = RENDERBASE_pix_max * cur_val;
		float rgb3[3] = { scaled_val, scaled_val, scaled_val };
		for (int i_rgb = 0; i_rgb < 3; i_rgb++)
			cur_hex->rgb[i_rgb] = rgb3[i_rgb];
	}
	for (int i = 0; i < 6; i++) {
		s_HexPlate* selLunaPlate = (m_lunaPlates->get(i));
		for (long i_hex = 0; i_hex < selLunaPlate->N; i_hex++) {
			s_Hex* cur_hex = selLunaPlate->get(i_hex);
			float cur_val = cur_hex->o;
			float scaled_val = RENDERBASE_pix_max * cur_val;
			float rgb3[3] = { scaled_val, scaled_val, scaled_val };
			int i_col = (i < 3) ? i : i - 3;
			if (scaled_val>=0.f) {
				rgb3[i_col] = 0.f;
			}
			else {
				int i1 = i_col-1;
				int i2 = i_col+1;
				if (i1 < 0)
					i1 += 3;
				if (i2 < 0)
					i2 += 3;
				if (i1 >= 3)
					i1 -= 3;
				if (i2 >= 3)
					i2 -= 3;
				rgb3[i1] = 0.f;
				rgb3[i2] = 0.f;
				rgb3[i_col] = fabs(rgb3[i_col]);
			}
			for (int i_rgb = 0; i_rgb < 3; i_rgb++)
				cur_hex->rgb[i_rgb] = rgb3[i_rgb];
		}
	}
	return ECODE_OK;
}
unsigned char TestLuna::fixLunaLocs(Img* baseImg) {
	s_2pt_i img_offset = { 0L, 0L };
	float half_w = (float)baseImg->getWidth() / 2.f;
	float half_h = (float)baseImg->getHeight() / 2.f;
	img_offset.x0 = Math::ftol(half_w);
	img_offset.x1 = Math::ftol(half_h);
	for (int i = 0; i < 6; i++) {
		s_HexPlate* selLunaPlate = (m_lunaPlates->get(i));
		for (long i_hex = 0; i_hex < selLunaPlate->N; i_hex++) {
			s_Hex* luna_hex = selLunaPlate->get(i_hex);
			s_rtHex* twisted_center_hex= (s_rtHex*)luna_hex->getHanging(0);
			s_2pt_i ij = { 0L, 0L };
			s_2pt pixLoc = n_HexBase::Loc(twisted_center_hex, m_selTwistedPlate->hexU, m_selTwistedPlate->RShex);
			ij.x0 = Math::ftol(pixLoc.x0) + img_offset.x0;
			ij.x1 = Math::ftol(pixLoc.x1) + img_offset.x1;
			luna_hex->i = ij.x0;
			luna_hex->j = ij.x1;
		}
	}
	return ECODE_OK;
}
unsigned char TestLuna::genLunaPrints(Img* lunaPrints[]) {
	for (int i = 0; i < 6; i++) {
		Img* cur_img = lunaPrints[i];
		genLunaPrint(cur_img, i);
	}
	return ECODE_OK;
}
unsigned char TestLuna::genLunaPrint(Img* lunaPrint, int lunaPrint_i) {
	s_HexPlate* selLunaPlate = (m_lunaPlates->get(lunaPrint_i));
	m_renderPlateLo->spawnHexPlateImg(m_selTwistedPlate, lunaPrint);
	s_2pt_i img_offset = { 0L, 0L };
	float half_w = (float)lunaPrint->getWidth() / 2.f;
	float half_h = (float)lunaPrint->getHeight() / 2.f;
	img_offset.x0 = Math::ftol(half_w);
	img_offset.x1 = Math::ftol(half_h);
	for (int i = 0; i < g_numTestHex; i++) {
		long test_hex_i = m_test_hex_i[i];
		m_renderPlateLo->renderHangingWeb(selLunaPlate, m_selTwistedPlate, test_hex_i, lunaPrint, img_offset);
	}
	return ECODE_OK;
}
unsigned char TestLuna::genLunaPlates(Img* lunaPlates[]) {
	for (int i = 0; i < 6; i++) {
		Img* cur_img = lunaPlates[i];
		s_HexPlate* selLunaPlate = (m_lunaPlates->get(i));
		/*debug*/
		s_Hex* test_hex = selLunaPlate->get(0);
		m_renderPlate->spawnHexPlateImg(selLunaPlate, cur_img);
	}
	return ECODE_OK;
}

unsigned char TestLuna::writeImages(Img* lunaPrints[], Img* lunaPlates[]) {
	for (int i = 0; i < 6; i++) {
		char fname[64];
		sprintf_s(fname, "Dat/luna_print_%d.tga", i);
		m_tgaImgOut->Release();
		m_tgaImgOut->Init(lunaPrints[i]->getImg(), (unsigned short)lunaPrints[i]->getWidth(), (unsigned short)lunaPrints[i]->getHeight(), false, IMAGE_RGB);
		m_tgaImgOut->Write(fname);
		sprintf_s(fname, "Dat/luna_plate_%d.tga", i);
		m_tgaImgOut->Release();
		m_tgaImgOut->Init(lunaPlates[i]->getImg(), (unsigned short)lunaPlates[i]->getWidth(), (unsigned short)lunaPlates[i]->getHeight(), false, IMAGE_RGB);
		m_tgaImgOut->Write(fname);
	}
	return ECODE_OK;
}

