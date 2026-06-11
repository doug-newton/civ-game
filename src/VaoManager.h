#ifndef VAO_MANAGER_H
#define VAO_MANAGER_H

#include <memory>
#include <unordered_map>
#include "Vao.h"
#include "VaoFactory.h"
#include "VaoPrimitive.h"

class VaoManager {
	public:
		std::shared_ptr<Vao> getVao(VaoPrimitive key);
	private:
		std::unordered_map<VaoPrimitive, Vao(*)()> vaoFunctions;
		std::unordered_map<VaoPrimitive, std::shared_ptr<Vao>> vaos;
};

#endif
