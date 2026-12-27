#include "Scheduler.h"

Define_Module(Scheduler);

Scheduler::Scheduler()
{
    schedulingEvent = nullptr;
}

Scheduler::~Scheduler()
{
    cancelAndDelete(schedulingEvent);
}

void Scheduler::initialize()
{
    nrUsers = par("gateSize").intValue();
    nrChannels = par("nrOfChannels").intValue();
    userWeights[0] = par("weight0").intValue();
    userWeights[1] = par("weight1").intValue();
    userWeights[2] = par("weight2").intValue();

    badUser = par("badUser").intValue();
    t0 = par("t0").doubleValueInUnit("s");
    t1 = par("t1").doubleValueInUnit("s");
    recoveryBoost = par("recoveryBoost").intValue();

    schedulingEvent = new cMessage("schedulingEvent");

    for (int i = 0; i < 10; i++) {
        queueLengths[i] = 0;
        lag[i] = 0;
    }

    lagVector[0].setName("LAG_0");
    lagVector[1].setName("LAG_1");
    lagVector[2].setName("LAG_2");
    weightVector[0].setName("Weight_0");
    weightVector[1].setName("Weight_1");
    weightVector[2].setName("Weight_2");

    scheduleAt(simTime(), schedulingEvent);
}

void Scheduler::handleMessage(cMessage *msg)
{
    for (int i = 0; i < nrUsers; i++) {
        if (msg->arrivedOn("rxInfo", i)) {
            queueLengths[i] = msg->par("ql_info");
            delete msg;
            return;
        }
    }

    if (msg == schedulingEvent) {
        bool idealAvailable[10];
        bool realAvailable[10];
        int realWeights[10];

        for (int i = 0; i < nrUsers; i++) {
            idealAvailable[i] = true;
            realAvailable[i] = true;

            if (i == badUser && simTime() >= t0 && simTime() < t1) {
                realAvailable[i] = false;
            }

            realWeights[i] = userWeights[i];

            if (realAvailable[i] && lag[i] > 0) {
                realWeights[i] += recoveryBoost;
            }
        }

        calculateWRR(idealBlocks, idealAvailable, userWeights);
        calculateWRR(realBlocks, realAvailable, realWeights);

        for (int i = 0; i < nrUsers; i++) {
            lag[i] += idealBlocks[i] - realBlocks[i];

            lagVector[i].record(lag[i]);
            weightVector[i].record(realWeights[i]);
        }

        for (int i = 0; i < nrUsers; i++) {
            if (realBlocks[i] > 0) {
                cMessage *cmd = new cMessage("cmd");

                cmd->addPar("nrBlocks");
                cmd->par("nrBlocks").setLongValue(realBlocks[i]);

                send(cmd, "txScheduling", i);
            }
        }

        scheduleAt(
            simTime() + par("schedulingPeriod").doubleValueInUnit("s"),
            schedulingEvent
        );
    }
}

void Scheduler::calculateWRR(int blocks[], const bool canReceive[], const int weights[])
{
    for (int i = 0; i < nrUsers; i++) {
        blocks[i] = 0;
    }

    int remainingBlocks = nrChannels;

    while (remainingBlocks > 0) {
        bool allocated = false;

        for (int i = 0; i < nrUsers && remainingBlocks > 0; i++) {
            if (!canReceive[i]) {
                continue;
            }

            for (int j = 0; j < weights[i] && remainingBlocks > 0; j++) {
                if (blocks[i] < queueLengths[i]) {
                    blocks[i]++;
                    remainingBlocks--;
                    allocated = true;
                }
            }
        }

        if (!allocated) {
            break;
        }
    }
}
