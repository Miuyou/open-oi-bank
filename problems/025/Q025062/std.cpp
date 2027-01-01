#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
int x[N], w[21];
long long a[N], b[N];
bool bad[1 << 20];

int main()
{
    int n, m;
    cin >> n >> m;
    for (int j = 0; j < m; ++j)
        cin >> w[j];
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s >> a[i] >> b[i];
        for (int j = 0; j < m; ++j)
        {
            if (s[j] == '1')
                x[i] |= 1 << j;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < i; ++j)
        {
            if (a[i] * b[j] != a[j] * b[i])
                bad[x[i] ^ x[j]] = 1;
        }
    }
    for (int j = 0; j < m; ++j)
    {
        for (int s = 0; s < (1 << m); ++s)
        {
            if (s >> j & 1)
                bad[s] |= bad[s ^ (1 << j)];
        }
    }
    long long ans = 1LL << 60;
    for (int s = 0; s < (1 << m); ++s)
    {
        if (bad[s])
            continue;
        long long sum = 0;
        for (int j = 0; j < m; ++j)
        {
            if (!(s >> j & 1))
                sum += w[j];
        }
        ans = min(ans, sum);
    }
    cout << ans;
}
