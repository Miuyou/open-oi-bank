#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
using State = pair<long long, int>;
int a[N];
vector<int> divs[N];
long long d[N];
priority_queue<State, vector<State>, greater<State>> q;
void relax(int x, long long t)
{
    if (t >= d[x])
        return;
    d[x] = t;
    q.push({t, x});
}
int main()
{
    int n, b;
    cin >> n >> b;
    for (int i = 1; i <= n / 2; ++i)
    {
        cin >> a[i];
        for (int x = i; x + i <= n; x += i)
            divs[x].push_back(i);
    }
    fill(d + 1, d + n + 1, inf);
    relax(1, 0);
    while (!q.empty())
    {
        auto [t, x] = q.top();
        q.pop();
        if (t != d[x])
            continue;
        if (x > 1)
            relax(x - 1, t + b);
        for (int v : divs[x])
            relax(x + v, t + a[v]);
    }
    cout << d[n];
}
