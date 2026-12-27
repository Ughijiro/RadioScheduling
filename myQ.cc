#include "myQ.h"

Define_Module(MyQ);

void MyQ::initialize()
{
    queue.setName("queue");
}

void MyQ::handleMessage(cMessage *msg)
{
    if (msg->arrivedOn("rxPackets")) {
        queue.insert(msg);
    }
    else if (msg->arrivedOn("rxScheduling")) {
        int nrOfRadioBlocks = msg->par("nrBlocks").longValue();
        delete msg;

        for (int j = 0; j < nrOfRadioBlocks && !queue.isEmpty(); j++) {
            cMessage *packet = (cMessage *)queue.pop();
            send(packet, "txPackets");
        }
    }

    int ql = queue.getLength();

    cMessage *qInfo = new cMessage("qInfo");
    qInfo->addPar("ql_info");
    qInfo->par("ql_info").setLongValue(ql);

    send(qInfo, "txInfo");
}
