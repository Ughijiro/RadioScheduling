#ifndef __SCHED_TST_SCHEDULER_H_
#define __SCHED_TST_SCHEDULER_H_

#include <omnetpp.h>

using namespace omnetpp;

class Scheduler : public cSimpleModule
{
public:
    Scheduler();
    ~Scheduler();

private:
    cMessage *schedulingEvent;

    int nrUsers;
    int nrChannels;

    int userWeights[10];
    int queueLengths[10];
    int realBlocks[10];
    int idealBlocks[10];
    int lag[10];

    int badUser;
    simtime_t t0;
    simtime_t t1;
    int recoveryBoost;

    cOutVector lagVector[3];
    cOutVector weightVector[3];

protected:
    void initialize() override;
    void handleMessage(cMessage *msg) override;
    void calculateWRR(int blocks[], const bool canReceive[], const int weights[]);
};

#endif
