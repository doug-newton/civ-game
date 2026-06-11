#include "VaoManager.h"

std::shared_ptr<Vao> VaoManager::getVao(VaoPrimitive key) {
	auto result = vaos.find(key);

	if (result == vaos.end()) {
		vaos[key] = std::make_shared<Vao>(VaoFactory::createPrimitive(key));
	}

	return vaos[key];
}
