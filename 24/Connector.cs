using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Text;

namespace _24
{
    [DebuggerDisplay("{Value}")]
    internal class Connector
    {
        public Connector(int value)
        {
            Value = value;
            IsTaken = value == 0;
        }

        public bool IsTaken { get; private set; }
        public int Value { get; }

        public void Take()
        {
            if (IsTaken)
            {
                throw new InvalidOperationException("Connector is already taken");
            }
            IsTaken = true;
        }

        public Connector Clone()
        {
            return new Connector(Value);
        }
    }
}
