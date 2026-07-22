//
// Created by low on 7/21/26.
//

#pragma once
#include <vector>


template<typename T>
class EventQueue {
private:
    std::vector<T> events;
public:
    void send(const T& event)
    {
        events.push_back(event);
    };

    const std::vector<T>& read() const
    {
        return events;
    }


    void clear()
    {
       events.clear();
    }
};


