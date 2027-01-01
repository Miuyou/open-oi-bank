#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int pre[N];
char last[N];
queue<int> q;
void add(int u, int v, char c)
{
    if (pre[v] != -2)
        return;
    pre[v] = u;
    last[v] = c;
    q.push(v);
}
int main()
{
    int n;
    string s, ans;
    cin >> n >> s;
    sort(s.begin(), s.end());
    fill(pre, pre + n, -2);
    for (char c : s)
        if (c != '0')
            add(-1, (c - '0') % n, c);
    while (!q.empty() && pre[0] == -2)
    {
        int x = q.front();
        q.pop();
        for (char c : s)
            add(x, (x * 10 + c - '0') % n, c);
    }
    if (pre[0] == -2)
    {
        cout << -1;
        return 0;
    }
    for (int x = 0; x != -1; x = pre[x])
        ans += last[x];
    reverse(ans.begin(), ans.end());
    cout << ans;
}
