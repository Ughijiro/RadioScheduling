#ifndef __SCHED_TST_SINK_H_
#define __SCHED_TST_SINK_H_

#include <omnetpp.h>

using namespace omnetpp;

class Sink : public cSimpleModule
{
private:
    simtime_t totalDelay[10];
    int packetCount[10];

protected:
    void initialize() override;
    void handleMessage(cMessage *msg) override;
    void finish() override;
};

#endif
