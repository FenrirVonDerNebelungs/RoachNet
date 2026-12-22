#pragma once
#ifndef PYTRANSLUNA_H
#define PYTRANSLUNA_H

#ifndef EYE_H
#include "../Eye/Eye.h"
#endif

#ifndef PARSETXT_H
#include "../FileIO/ParseTxt.h"
#endif

class PyTransLuna :public Base{
public:
	PyTransLuna();
	~PyTransLuna();
	unsigned char init(s_Eye* seye);
protected:
	/*not owned*/
	s_Eye* m_seye;

	int m_numLunaXs;
	unsigned char genLunaOut(const Img& img, s_datLine* Xs);
};

#endif