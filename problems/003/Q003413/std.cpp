#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct Node
{
    long long cnt, sum, sq;
} f[20][20][2];
char s[25];
int main()
{
    int k;
    cin >> s >> k;
    int n = strlen(s);
    f[0][0][1].cnt = 1;
    for (int i = 0; i < n; ++i)
    {
        int x = s[i] - '0';
        for (int j = 0; j <= k; ++j)
        {
            for (int t = 0; t < 2; ++t)
            {
                int hi = t ? x : 9;
                Node p = f[i][j][t];
                for (int d = 0; d <= hi; ++d)
                {
                    int r = j + (d != 0);
                    if (r > k)
                        continue;
                    Node &q = f[i + 1][r][t && d == x];
                    q.cnt = (q.cnt + p.cnt) % mod;
                    q.sum = (q.sum + 10 * p.sum + d * p.cnt) % mod;
                    q.sq = (q.sq + 100 * p.sq + 20 * d * p.sum + d * d * p.cnt) % mod;
                }
            }
        }
    }
    cout << (f[n][k][0].sq + f[n][k][1].sq) % mod;
}
