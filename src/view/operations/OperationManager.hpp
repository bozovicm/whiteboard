#pragma once

#include <QHash>
#include "Operation.hpp"
#include "Response.hpp"

template <typename T>
class OperationManager {
private:
    QHash<QUuid, Operation<T> *> _operations;
    QUuid _nullId = QUuid();

    QUuid getNewId() {
        QUuid newId = QUuid();

        do {
            newId = QUuid::createUuid();
        } while (_operations.find(newId) != _operations.end());

        return newId;
    }

public:
    OperationManager() = default;
    ~OperationManager() {
        for (auto op: _operations) {
            delete op;
        }
    }

    template <typename Op, typename... Args>
    Op* create(T* t, Args&&... args) {
        QUuid id = getNewId();

        Op* op = new Op(id, std::forward<Args>(args)...);
        _operations.insert(id, op);
        op->commit(t);

        return op;
    }

    bool exists(QUuid id) {
        return (id != _nullId)
               && (_operations.find(id) != _operations.end());
    }

    void add(Operation<T>* op, T* t) {
        _operations.insert(op->id, op);
        op->commit(t);
    }

    void remove(QUuid opId) {
        delete _operations[opId];
        _operations.remove(opId);
    }

    Operation<T>* get(QUuid opId) {
        auto it = _operations.find(opId);
        if (it == _operations.end()) return nullptr;
        return it.value();
    }

    bool resolve(const Response& response, T* t) {
        bool resolved = false;
        if (exists(response.pendingOpId())) {
            auto* operation = _operations[response.pendingOpId()];
            if (!response.valid()) {
                operation->rollback(t);
            }

            remove(response.pendingOpId());
            resolved = true;
        }

        return resolved;
    }
};
