#include "TestUtil.h"
#include <cstring>
#include <unity.h>

#if HAS_SCREEN
#include "input/InputBroker.h"
#include "mesh/NodeDB.h"
#include "mesh/Router.h"
#include "modules/CannedMessageModule.h"

namespace
{
NodeDB *savedNodeDb = nullptr;
InputBroker *savedInputBroker = nullptr;
Router *savedRouter = nullptr;

NodeDB *testNodeDb = nullptr;
InputBroker *testInputBroker = nullptr;
} // namespace

void setUp(void)
{
    initializeTestEnvironment();

    savedNodeDb = nodeDB;
    savedInputBroker = inputBroker;
    savedRouter = router;

    testNodeDb = new NodeDB();
    nodeDB = testNodeDb;
    myNodeInfo.my_node_num = 0x01020304;

    meshtastic_NodeInfoLite node = {};
    node.num = 0x01020399;
    node.has_user = true;
    node.user.public_key.size = 32;
    strncpy(node.user.long_name, "TestNode", sizeof(node.user.long_name) - 1);
    testNodeDb->meshNodes->push_back(node);
    testNodeDb->numMeshNodes = testNodeDb->meshNodes->size();

    testInputBroker = new InputBroker();
    inputBroker = testInputBroker;

    // Regression setup: updateDestinationSelectionList() should not require router allocations.
    router = nullptr;
}

void tearDown(void)
{
    delete testInputBroker;
    testInputBroker = nullptr;

    delete testNodeDb;
    testNodeDb = nullptr;

    nodeDB = savedNodeDb;
    inputBroker = savedInputBroker;
    router = savedRouter;
}

static void test_updateDestinationSelectionList_doesNotDependOnRouterAllocation()
{
    CannedMessageModule module;
    module.updateDestinationSelectionList();

    // If this returns, updateDestinationSelectionList() did not dereference router.
    TEST_ASSERT_NULL(router);
}

#else
void setUp(void) {}
void tearDown(void) {}
static void test_updateDestinationSelectionList_doesNotDependOnRouterAllocation()
{
    TEST_PASS();
}
#endif

extern "C" void setup()
{
    UNITY_BEGIN();
    RUN_TEST(test_updateDestinationSelectionList_doesNotDependOnRouterAllocation);
    exit(UNITY_END());
}

extern "C" void loop() {}
