#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int l[N], r[N];
long long v[N], c[N], t[N];
int main()
{
    int n, k, m = 0;
    cin >> n >> k;
    bool open = false;
    long long cost = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        if (x < 0)
        {
            cost = max(cost, -x);
            open = false;
        }
        else
        {
            if (!open)
            {
                l[++m] = i;
                c[m] = m == 1 ? 0 : cost;
                cost = 0;
                open = true;
            }
            r[m] = i;
            v[m] += x;
        }
    }
    long long s = 0, best = LLONG_MIN;
    int x = 0, y = 0;
    deque<int> q;
    for (int j = 1; j <= m; ++j)
    {
        t[j] = s - c[j];
        s = t[j] + v[j];
        while (!q.empty() && q.front() < j - k)
            q.pop_front();
        while (!q.empty() && t[q.back()] >= t[j])
            q.pop_back();
        q.push_back(j);
        int i = q.front(), len = r[j] - l[i];
        long long score = s - t[i];
        if (score > best || (score == best && (len < y - x || (len == y - x && l[i] < x))))
        {
            best = score;
            x = l[i];
            y = r[j];
        }
    }
    cout << best << " " << x << " " << y;
}
