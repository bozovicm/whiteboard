#include <catch2/catch_test_macros.hpp>
#include <QUuid>
#include "OperationManager.hpp"
#include "Page.hpp"

struct MockTarget {
    int value = 0;
};

class MockOperation : public Operation<MockTarget> {
public:
    bool commitCalled = false;
    bool rollbackCalled = false;

    MockOperation(QUuid id)
        : Operation(id) {
    }

    void commit(MockTarget* target) override {
        commitCalled = true;
    }

    void rollback(MockTarget* target) override {
        rollbackCalled = true;
    }

    void update(QUuid elementId, const DrawableData &data) override {

    }
};

class MockResponse : public Response {
public:
    MockResponse(QUuid id, bool valid) : Response(id, 0, valid) {}
};

TEST_CASE("OperationManager: create creates a new operation", "[OperationManager]") {
    // Arrange
    OperationManager<MockTarget> manager;
    MockTarget target;

    // Act
    auto* op = manager.create<MockOperation>(&target);
    QUuid id = op->id;

    // Assert
    REQUIRE(id != QUuid());
    REQUIRE(manager.exists(id) == true);
    REQUIRE(manager.get(id) == op);
    REQUIRE(op->commitCalled == true);
}

TEST_CASE("OperationManager: existence check for non-existing QUuids", "[OperationManager]") {
    // Arrange
    OperationManager<MockTarget> manager;
    QUuid randomId = QUuid::createUuid();
    QUuid nullId = QUuid();

    // Act & Assert
    REQUIRE(manager.exists(randomId) == false);
    REQUIRE(manager.exists(nullId) == false);
    REQUIRE(manager.get(randomId) == nullptr);
}

TEST_CASE("OperationManager: add and remove operations", "[OperationManager]") {
    // Arrange
    OperationManager<MockTarget> manager;
    MockTarget target;
    QUuid id = QUuid::createUuid();
    auto* op = new MockOperation(id);

    // Act
    manager.add(op, &target);
    bool existsAfterAdd = manager.exists(id);

    manager.remove(id);
    bool existsAfterRemove = manager.exists(id);

    // Assert
    REQUIRE(existsAfterAdd == true);
    REQUIRE(op->commitCalled == true);
    REQUIRE(existsAfterRemove == false);
}

// Resolution Logic
TEST_CASE("OperationManager: resolving with a valid response", "[OperationManager]") {
    // Arrange
    OperationManager<MockTarget> manager;
    MockTarget target;
    auto* op = manager.create<MockOperation>(&target);
    QUuid id = op->id;
    MockResponse validResponse(id, true);

    // Act
    bool resolved = manager.resolve(validResponse, &target);

    // Assert
    REQUIRE(resolved == true);
    REQUIRE(manager.exists(id) == false);
    REQUIRE(op->rollbackCalled == false); // Should NOT rollback if valid
}

TEST_CASE("OperationManager: resolving with an invalid response, should rollback", "[OperationManager]") {
    // Arrange
    OperationManager<MockTarget> manager;
    MockTarget target;

    auto* op = new MockOperation(QUuid::createUuid());
    QUuid id = op->id;
    manager.add(op, &target);

    MockResponse invalidResponse(id, false);

    // Act
    bool resolved = manager.resolve(invalidResponse, &target);

    // Assert
    REQUIRE(resolved == true);
    REQUIRE(manager.exists(id) == false);
    REQUIRE(op->rollbackCalled == true); // Should trigger rollback
}

TEST_CASE("OperationManager: resolving a non-existent operation", "[OperationManager]") {
    // Arrange
    OperationManager<MockTarget> manager;
    MockTarget target;
    MockResponse response(QUuid::createUuid(), true);

    // Act
    bool resolved = manager.resolve(response, &target);

    // Assert
    REQUIRE(resolved == false);
}
