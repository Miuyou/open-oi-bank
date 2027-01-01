#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct line
{
    long long a, b;
    int id;
    bool operator<(const line &v) const
    {
        if (a != v.a)
            return a < v.a;
        if (b != v.b)
            return b > v.b;
        return id < v.id;
    }
} a[N], st[N];
bool use[N];
bool bad(line x, line y, line z)
{
    return (y.b - z.b) * (y.a - x.a) <= (x.b - y.b) * (z.a - y.a);
}
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].a >> a[i].b;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1 && a[i].a == a[i - 1].a)
            continue;
        while (top > 1 && bad(st[top - 1], st[top], a[i]))
            --top;
        st[++top] = a[i];
    }
    for (int i = 1; i <= top; ++i)
        use[st[i].id] = 1;
    cout << top << "\n";
    for (int i = 1; i <= n; ++i)
        if (use[i])
            cout << i << (--top ? " " : "\n");
}
