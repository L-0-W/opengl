//
// Created by low on 7/20/26.
//

#pragma once
#include <functional>
#include <vector>

#include "Color.h"
#include "EventQueue.h"
#include "World.h"


namespace EVENTS {
    struct ChangeColorEvent { Color new_color; };
}

class Commands
    {
        private:
            std::vector<std::function<void(World&)>> command_buffer;
        public:
            template<typename T>
            void insert_resource(T resource)
                {
                    command_buffer.push_back([res = std::move(resource)](World& world) mutable {
                        world.insert_resource(std::move(res));
                    });
                }

                template<typename E>
                void send_event(E event)
                {
                    command_buffer.push_back([evt = std::move(event)](World& world) mutable {
                        if (!world.has_resource<EventQueue<E>>()) {
                            world.insert_resource(EventQueue<E>{});
                        }

                        world.get_resource<EventQueue<E>>().send(std::move(evt));
                    });
                }

                void apply(World &world)
                {
                    for (auto& cmd: command_buffer) {
                        cmd(world);
                    }
                }
    };
