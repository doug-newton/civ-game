#ifndef ECS_VIEW_H
#define ECS_VIEW_H

#include "ComponentStore.h"
#include "EntityId.h"

#include <tuple>
#include <cstddef>

namespace ecs {

	template<typename MainComponent, typename... OtherComponents>
	class View {

		public:

			View(ComponentStore<MainComponent>& mainStore, ComponentStore<OtherComponents>&... otherStores)
				:
					mainStore(mainStore),
					otherStores(otherStores...)
			{
			}

			template<typename Callback>
			void forEach(Callback callback) {
				for (std::size_t i = 0; i < mainStore.size(); ++ i) {
					EntityId id = mainStore.ownerAt(i);

					std::apply([&](ComponentStore<OtherComponents>&... others) {
						if ((others.has(id) && ... )) {
							callback(id, *mainStore.componentAt(i), *others.get(id)...);
						}
					}, otherStores);
				}
			}

		private:

			ComponentStore<MainComponent>& mainStore;
			std::tuple<ComponentStore<OtherComponents>&...> otherStores;

	};

};

#endif
