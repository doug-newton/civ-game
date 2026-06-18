#ifndef VAO_FACTORY_H
#define VAO_FACTORY_H

#include "Vao.h"
#include <unordered_map>
#include "VaoPrimitive.h"

class VaoFactory {
	public:
		static Vao createPrimitive(VaoPrimitive type);
	private:
		static std::unordered_map<VaoPrimitive, Vao(*)()> functionLookup;
		static Vao colorfulQuad();
		static Vao plainQuad();
		static Vao texturedQuad();
};

#endif
