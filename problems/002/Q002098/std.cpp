#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
int main()
{
    int n, q;
    ull x;
    cin >> n >> x >> q;
    ull mask = n == 64 ? ULLONG_MAX : (1ULL << n) - 1;
    while (q--)
    {
        char op;
        long long t;
        cin >> op >> t;
        int k = t % n;
        if (op == 'R')
            k = (n - k) % n;
        if (k)
            x = ((x << k) & mask) | (x >> (n - k));
        cout << x << "\n";
    }
}
