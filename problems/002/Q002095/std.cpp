#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x;
    int q;
    cin >> x >> q;
    while (q--)
    {
        string op;
        int i;
        cin >> op >> i;
        long long b = 1LL << i;
        if (op == "ON")
            x |= b;
        if (op == "OFF")
            x &= ~b;
        if (op == "FLIP")
            x ^= b;
        if (op == "ASK")
            cout << ((x >> i) & 1) << "\n";
    }
    cout << x;
}
