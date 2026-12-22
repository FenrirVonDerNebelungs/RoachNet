#include "PyTransLuna.h"

unsigned char PyTransLuna::init(s_Eye* seye) {
	if (seye == NULL)
		return ECODE_ABORT;
	m_seye = seye;
	return ECODE_OK;
}
unsigned char PyTransLuna::genLunaOut(const Img& img, s_datLine* Xs) {
	if (Xs == NULL)
		return ECODE_ABORT;
	s_EyeCore* first_eye_core = m_seye->eyeCores[0];
	s_EyeNets first_nets_inst = first_eye_core->nets[0];
	s_NNet* first_nnet_inst = first_nets_inst.nets[0];
	s_Node_w* os = new s_Node_w[m_numLunaXs];
	int len_os = n_NNet::getLinkedBaseOs(first_nnet_inst, os);
	if (len_os != m_numLunaXs)
		return ECODE_FAIL;
	for (int i = 0; i < len_os; i++) {
		Xs->v[i] = os[i].w;
	}
	delete[] os;
	Xs->n = len_os;
	return ECODE_OK;
}