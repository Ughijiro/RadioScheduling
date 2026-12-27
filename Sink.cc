#include "Sink.h"

Define_Module(Sink);

void Sink::initialize()
{
    for (int i = 0; i < 10; i++) {
        totalDelay[i] = 0;
        packetCount[i] = 0;
    }
}

void Sink::handleMessage(cMessage *msg)
{
    simtime_t lifetime = simTime() - msg->getCreationTime();

    for (int i = 0; i < 3; i++) {
        if (msg->arrivedOn("rxPackets", i)) {
            totalDelay[i] += lifetime;
            packetCount[i]++;
            break;
        }
    }

    delete msg;
}

void Sink::finish()
{
    for (int i = 0; i < 3; i++) {
        if (packetCount[i] > 0) {
            double averageDelay = totalDelay[i].dbl() / packetCount[i];

            recordScalar(("AverageDelay_User" + std::to_string(i)).c_str(),
                         averageDelay * 1000, "ms");
        }
    }
}
