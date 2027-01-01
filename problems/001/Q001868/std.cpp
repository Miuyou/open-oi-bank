#include <bits/stdc++.h>
using namespace std;
const int N = 2000000 + 10;
int ch[N][2], tot;
bool ed[N];
char s[N];
priority_queue<long long, vector<long long>, greater<long long>> q;
int main()
{
    int n;
    cin >> n;
    bool ok = 1;
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w, x = 0;
        scanf("%d%s", &w, s);
        q.push(w);
        for (int j = 0; s[j]; ++j)
        {
            if (ed[x])
                ok = 0;
            int c = s[j] - '0';
            if (!ch[x][c])
                ch[x][c] = ++tot;
            x = ch[x][c];
            sum += w;
        }
        if (ed[x] || ch[x][0] || ch[x][1])
            ok = 0;
        ed[x] = 1;
    }
    while (q.size() > 1)
    {
        long long t = q.top();
        q.pop();
        t += q.top();
        q.pop();
        q.push(t);
        ans += t;
    }
    puts(ok && sum == ans ? "YES" : "NO");
}
