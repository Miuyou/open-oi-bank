#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    cin >> n >> k;
    queue<long long> q;
    for (int i = 1; i <= n; ++i)
    {
        long long t;
        int d;
        scanf("%lld%d", &t, &d);
        while (!q.empty() && q.front() <= t)
            q.pop();
        if ((int)q.size() == k)
        {
            puts("-1");
            continue;
        }
        if (!q.empty())
            t = max(t, q.back());
        q.push(t + d);
        printf("%lld\n", q.back());
    }
}
