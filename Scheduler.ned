simple Scheduler
{
    parameters:
        double schedulingPeriod @unit(ms) = default(1 ms);
        int gateSize;
        int nrOfChannels = default(10);

        int weight0 = default(1);
        int weight1 = default(1);
        int weight2 = default(1);

        int badUser = default(1);
        double t0 @unit(ms) = default(20 ms);
        double t1 @unit(ms) = default(25 ms);

        int recoveryBoost = default(3);

    gates:
        output txScheduling[gateSize];
        input rxInfo[gateSize];
}