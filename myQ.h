#ifndef __SCHED_TST_MYQ_H_
#define __SCHED_TST_MYQ_H_

#include <omnetpp.h>

using namespace omnetpp;

class MyQ : public cSimpleModule
{
protected:
    cQueue queue;

    void initialize() override;
    void handleMessage(cMessage *msg) override;
};

#endif
