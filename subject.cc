#include "subject.h"

void Subject::attach(Observer *o) {
    observers.emplace_back(o);
}

void Subject::detach(Observer *o) {
    // TODO: Remove from observers
}

void Subject::notifyObservers() {
    for (auto &ob : observers) ob->notify(*this);
}
