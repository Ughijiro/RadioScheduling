simple Source
{
    parameters:
        double sendIaTime @unit(ms) = default(10 ms);

    gates:
        output txPackets;
}