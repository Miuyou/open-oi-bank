#include <bits/stdc++.h>
using namespace std;
int mod;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
const int N = 125;
using Row = array<long long, N>;
int m;
Row read()
{
    Row a{};
    for (int i = 0; i < m; ++i)
        scanf("%lld", &a[i]);
    return a;
}
struct Basis
{
    Row b[N]{};
    int r = 0;
    bool insert(Row a)
    {
        for (int i = 0; i < m; ++i)
        {
            if (!a[i])
                continue;
            if (!b[i][i])
            {
                long long k = power(a[i], mod - 2);
                for (int j = i; j < m; ++j)
                    b[i][j] = k * a[j] % mod;
                ++r;
                return true;
            }
            long long k = a[i];
            for (int j = i; j < m; ++j)
                a[j] = (a[j] - k * b[i][j] % mod + mod) % mod;
        }
        return false;
    }
};
int main()
{
    int n;
    cin >> n >> m >> mod;
    Basis t;
    vector<int> id;
    for (int i = 1; i <= n; ++i)
        if (t.insert(read()))
            id.push_back(i);
    cout << t.r << "\n";
    for (int i = 0; i < t.r; ++i)
        cout << id[i] << (i + 1 == t.r ? '\n' : ' ');
}
