using System;
using System.IO;

namespace AdventOfCode2017._22
{
    internal class Challenge22
    {
        private readonly string input;

        public Challenge22(string input)
        {
            this.input = input;
        }

        public long SolveFirst(long numberOfBursts)
        {
            var map = GridMap.FromInput(input);
            var worm = Worm.FromInput(input);
            //map.Print(-3, -3, 9, 9);

            long numberOfInfestation = 0;
            for (long i = 0; i < numberOfBursts; i++)
            {
                var isInfested = map.IsInfested(worm.Position);
                if (isInfested)
                {
                    worm.TurnRight();
                    map.Clean(worm.Position);
                }
                else
                {
                    worm.TurnLeft();
                    map.Infest(worm.Position);
                    numberOfInfestation++;
                }
                worm.Move();

                //map.Print(-3, -3, 9, 9);
            }

            return numberOfInfestation;
        }

        public long SolveSecond(long numberOfBursts)
        {
            var map = GridMap.FromInput(input);
            var worm = Worm.FromInput(input);
            //map.Print(-3, -3, 9, 9);

            long numberOfInfestation = 0;
            for (long i = 0; i < numberOfBursts; i++)
            {
                if (map.IsInfested(worm.Position))
                {
                    worm.TurnRight();
                    map.Flag(worm.Position);
                }
                else if (map.IsFlagged(worm.Position))
                {
                    worm.Reverse();
                    map.Clean(worm.Position);
                }
                else if(map.IsWeakend(worm.Position))
                {
                    map.Infest(worm.Position);
                    numberOfInfestation++;
                }
                else
                {
                    worm.TurnLeft();
                    map.Weaken(worm.Position);
                }
                worm.Move();

                //map.Print(-3, -3, 9, 9);
            }

            return numberOfInfestation;
        }

        public static void RunFirstTestCases()
        {
            var testInput = @"..#
                         #.. 
                         ...";
            RunTestCase((c, i) => c.SolveFirst(i), testInput, 7, 5);

            RunTestCase((c, i) => c.SolveFirst(i), testInput, 70, 41);

            var input = File.ReadAllText(@".\input.txt");
            RunCase((c, i) => c.SolveFirst(i), input, 10000);
        }

        internal static void RunSecondTestCases()
        {
            var testInput = @"..#
                         #.. 
                         ...";
            RunTestCase((c, i) => c.SolveSecond(i), testInput, 100, 26);

            RunTestCase((c, i) => c.SolveSecond(i), testInput, 10000000, 2511944);

            var input = File.ReadAllText(@".\input.txt");
            RunCase((c, i) => c.SolveSecond(i), input, 10000000);
        }

        private static long RunCase(Func<Challenge22, long, long> action, string input, long numberOfBursts)
        {

            var challenge = new Challenge22(input);

            var solution = action(challenge, numberOfBursts);
            Console.WriteLine($"Solution: {solution}");

            return solution;
        }

        private static void RunTestCase(Func<Challenge22, long, long> action, string input, long numberOfBursts, long expectedResult)
        {
            var actual = RunCase(action, input, numberOfBursts);
            if (actual != expectedResult)
            {
                Console.WriteLine($"Failed. Expected: {expectedResult}");
            }
        }
    }
}
