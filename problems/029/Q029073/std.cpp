#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int w;
        unsigned long long x;
        long long k;
        cin >> w >> x >> k;
        int b = w == 64 ? 64 : 32;
        if (k < 0 || k >= b)
        {
            cout << "INVALID\n";
            continue;
        }
        unsigned long long mask = 1ULL << k;
        cout << mask << " " << ((x & mask) != 0) << "\n";
    }
}
