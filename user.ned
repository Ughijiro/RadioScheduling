import MyQ;
import Source;

module User
{
    gates:
        output txPackets;
        output txInfo;
        input rxScheduling;

    submodules:
        generator: Source;
        queue: MyQ;

    connections:
        rxScheduling --> queue.rxScheduling;
        generator.txPackets --> queue.rxPackets;
        queue.txPackets --> txPackets;
        queue.txInfo --> txInfo;
}