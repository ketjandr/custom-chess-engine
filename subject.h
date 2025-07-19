#ifndef SUBJECT_H
#define SUBJECT_H

#include <vector>
#include "observer.h"

class Subject {
    std::vector<Observer *> observers;

public:
    void attach(Observer *o);  // Add observer
    void detach(Observer *o);  // Remove observer
    void notifyObservers();    // Notify all observers
    virtual ~Subject() = default;
};

#endif
