#ifndef ECS_COMPONENT_STORE_H
#define ECS_COMPONENT_STORE_H

#include "EntityId.h"
#include <vector>
#include <cstdint>
#include <cstddef>

namespace ecs {

	template <typename T>
		class ComponentStore {

			//	sparse set: maps entity index -> data position
			std::vector<std::size_t> positions;

			//	dense set: data
			std::vector<T> components;
			//	dense set: ids in concert with data
			std::vector<EntityId> owners;

			public:

			ComponentStore(std::size_t maxEntities)
				:
					positions(maxEntities, 0)
			{
				components.reserve(maxEntities);
				owners.reserve(maxEntities);
			}

			ComponentStore() = delete;

			void add(EntityId id, T component) {
				if (id.isBlank()) {
					return;
				}

				std::size_t pos = positions[id.index];

				if (pos < owners.size() && owners[pos].index == id.index) {
					if (owners[pos].generation == id.generation) {
						return;
					}
					owners[pos] = id;
					components[pos] = component;
				}
				else {
					pos = owners.size();
					owners.push_back(id);
					components.push_back(component);
					positions[id.index] = pos;
				}
			}

			void remove(EntityId id) {
				if (!has(id)) {
					return;
				}

				std::size_t pos = positions[id.index];
				std::size_t last_pos = owners.size() - 1;
				std::uint32_t last_index = owners[last_pos].index;

				positions[last_index] = pos;
				owners[pos] = owners[last_pos];
				components[pos] = components[last_pos];

				owners.pop_back();
				components.pop_back();
			}

			bool has(EntityId id) const {
				std::size_t position = positions[id.index];

				return
					position < owners.size() &&
					owners[position].index == id.index &&
					owners[position].generation == id.generation;
			}

			T* get(EntityId id) {
				if (!has(id)) {
					return nullptr;
				}

				return &components[positions[id.index]];
			}

			std::size_t size() const {
				return owners.size();
			}

			EntityId ownerAt(std::size_t pos) const {
				return owners[pos];
			}

			T* componentAt(std::size_t pos) {
				return &components[pos];
			}

		};

}

#endif
