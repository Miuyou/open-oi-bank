#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
long long c[N];
bool bad[N];
int main()
{
    int m;
    cin >> m;
    for (int i = 1; i <= m; ++i)
        cin >> c[i];
    vector<int> primes;
    for (int i = 2; i <= m; ++i)
    {
        if (!bad[i])
            primes.push_back(i);
        for (int p : primes)
        {
            if (p > m / i)
                break;
            bad[i * p] = true;
            if (i % p == 0)
                break;
        }
    }
    for (int p : primes)
    {
        for (int d = 1; d <= m / p; ++d)
            c[d] -= c[d * p];
    }
    for (int i = 1; i <= m; ++i)
    {
        if (c[i] < 0)
        {
            cout << -1;
            return 0;
        }
    }
    for (int i = 1; i <= m; ++i)
        cout << c[i] << " ";
}
