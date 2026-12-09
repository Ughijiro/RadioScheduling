//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
// 

#include "Sink.h"

Define_Module(Sink);

void Sink::initialize()
{
    // lifetimeSignal = registerSignal("lifetime");
    for(int i = 0; i < 10; i++){
        totalDelay[i] = 0;
        packetCount[i] = 0;
    }

}

void Sink::handleMessage(cMessage *msg)
{
    simtime_t lifetime = simTime() - msg->getCreationTime();

    for (int i = 0; i < 3; i++) {
        if (msg->arrivedOn("rxPackets", i)) {
            //do something msg is from user [i]
            totalDelay[i] += lifetime;
            packetCount[i]++;
            break;
        }
    }

    EV << "Received " << msg->getName()
       << ", lifetime: " << lifetime << "s" << endl;

    // emit(lifetimeSignal, lifetime);

    delete msg;
}

void Sink::finish()
{
    for (int i = 0; i < 3; i++) {
        if (packetCount[i] > 0) {
            double averageDelay = totalDelay[i].dbl() / packetCount[i];

            recordScalar(("AverageDelay_User" + std::to_string(i)).c_str(),
                         averageDelay * 1000, "ms");

            EV << "User " << i
               << " | Packets: " << packetCount[i]
               << " | Average Delay: " << averageDelay * 1000
               << " ms" << endl;
        }
    }
}
