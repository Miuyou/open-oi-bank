#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int cnt[N * 2];
set<long long> s;
int main()
{
    int n, m = 1;
    cin >> n;
    while (n--)
    {
        long long x;
        scanf("%lld", &x);
        int ans = 0;
        if (!s.count(x))
        {
            if ((int)s.size() == m)
            {
                fill(cnt, cnt + m * 2, 0);
                for (long long y : s)
                {
                    int p = y % (2 * m);
                    if (p >= m)
                        ans++;
                    cnt[p]++;
                }
                m *= 2;
            }
            cnt[x % m]++;
            s.insert(x);
        }
        printf("%d %d %d\n", m, cnt[x % m], ans);
    }
}
