#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct List
{
    int a[N], n;
    long long s[N];
    void add(int x)
    {
        a[++n] = x;
    }
    void init()
    {
        sort(a + 1, a + n + 1);
        for (int i = 1; i <= n; ++i)
            s[i] = s[i - 1] + a[i];
    }
    long long get(int d)
    {
        int p = lower_bound(a + 1, a + n + 1, d) - a;
        return s[n] - s[p - 1] - 1LL * (n - p + 1) * (d - 1);
    }
} u, v;
pair<int, int> room[N];
int main()
{
    int n, q, k;
    cin >> n >> q >> k;
    for (int i = 1; i <= n; ++i)
        cin >> room[i].first >> room[i].second;
    sort(room + 1, room + n + 1);
    priority_queue<int, vector<int>, greater<int>> h;
    for (int i = 1; i <= n;)
    {
        int a = room[i].first;
        while (i <= n && room[i].first == a)
        {
            h.push(room[i].second);
            if ((int)h.size() > k)
                h.pop();
            ++i;
        }
        if ((int)h.size() < k)
            continue;
        int b = i <= n ? room[i].first - 1 : 1000000000;
        u.add(h.top() - a + 1);
        v.add(h.top() - b);
    }
    u.init();
    v.init();
    while (q--)
    {
        int d;
        cin >> d;
        cout << u.get(d) - v.get(d) << "\n";
    }
}
