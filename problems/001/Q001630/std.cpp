#include <bits/stdc++.h>
using namespace std;
int n, t[200010];
queue<int> p[10];
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
        t[x] += v;
}
int sum(int x)
{
    int v = 0;
    for (; x; x -= x & -x)
        v += t[x];
    return v;
}
int main()
{
    long long k;
    string s, ans;
    cin >> n >> k >> s;
    for (int i = 1; i <= n; ++i)
    {
        p[s[i - 1] - '0'].push(i);
        add(i, 1);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j < 10; ++j)
        {
            if (p[j].empty())
                continue;
            int x = p[j].front(), v = sum(x - 1);
            if (v > k)
                continue;
            k -= v;
            ans += '0' + j;
            p[j].pop();
            add(x, -1);
            break;
        }
    }
    cout << ans;
}
