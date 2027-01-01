#include <bits/stdc++.h>
using namespace std;
int main()
{
    string a, b;
    int x, y;
    long long t;
    cin >> a >> b >> x >> y >> t;
    int n = a.size(), m = b.size(), p = lcm(n, m), cnt = 0, rest = 0;
    for (int i = 0; i < p; ++i)
        if (a[(x - 1 + i) % n] == '1' && b[(y - 1 + i) % m] == '1')
        {
            cnt++;
            if (i < t % p)
                rest++;
        }
    cout << t / p * cnt + rest;
}
