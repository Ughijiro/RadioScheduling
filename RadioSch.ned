import User;
import Sink;
import Scheduler;

network RadioSch2
{
    parameters:
        int usersCount;

    submodules:
        scheduler: Scheduler {
            gateSize = parent.usersCount;
        }

        sink: Sink {
            gateSize = parent.usersCount;
        }

        user[usersCount]: User;

    connections:
        for i = 0..usersCount - 1 {
            scheduler.txScheduling[i] --> user[i].rxScheduling;
            user[i].txPackets --> sink.rxPackets[i];
            user[i].txInfo --> scheduler.rxInfo[i];
        }
}