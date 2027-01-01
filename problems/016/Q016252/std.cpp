#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
struct node
{
    long long m, c, s;
} st[N];
int top;
long long p, total, x, y;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        long long w;
        cin >> w;
        node t = {a[i], 1, p};
        while (top && st[top].m >= t.m)
        {
            node u = st[top--];
            x -= u.m * u.c;
            y -= u.m * u.s;
            t.c += u.c;
            t.s += u.s;
        }
        st[++top] = t;
        x += t.m * t.c;
        y += t.m * t.s;
        p += w;
        total += w * i * a[i];
        cout << total - (p * x - y) << (i == n ? '\n' : ' ');
    }
}
