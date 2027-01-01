#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
string p[100005], actual;
bool diff[100005];

int main()
{
    int n, k;
    cin >> n >> k >> actual;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        for (int j = 0; j < k; ++j)
            if (p[i][j] != p[1][j])
                diff[j] = true;
    }
    int ways = 1, cnt = 0;
    for (int j = 0; j < k; ++j)
    {
        if (!diff[j] && actual[j] == '?')
            ways = ways * 2 % mod;
    }
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 0; j < k; ++j)
        {
            if (diff[j] && actual[j] != '?' && actual[j] != p[i][j])
                ok = false;
        }
        if (ok)
            ++cnt;
    }
    cout << 1LL * ways * cnt % mod;
}
