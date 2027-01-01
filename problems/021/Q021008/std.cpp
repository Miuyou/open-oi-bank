#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
struct node
{
    long long t;
    int x;
} a[N], b[N];
int n, k, pos[N];
long long m, ans[N];
void pass(int w)
{
    fill(pos, pos + n, 0);
    for (int i = 0; i < n; ++i)
        ++pos[a[i].t / w % n];
    int s = 0;
    for (int j = 0; j < n; ++j)
    {
        int c = pos[j];
        pos[j] = s;
        s += c;
    }
    for (int i = 0; i < n; ++i)
    {
        int j = a[i].t / w % n;
        b[pos[j]++] = a[i];
    }
    copy(b, b + n, a);
}
long long at(int i)
{
    return a[i % n].t + i / n * m;
}
int main()
{
    cin >> n >> k >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i].t >> a[i].x;
    pass(1);
    pass(n);
    long long base = 0;
    for (int i = 0; i < n; ++i)
        base = max(base, at(i + 1) - at(i));
    fill(ans + 1, ans + k + 1, base);
    int h = 1;
    while (h < n && a[h - 1].x == a[h].x)
        ++h;
    if (h == n)
        ans[a[0].x] = m;
    else
    {
        for (int i = h; i < h + n;)
        {
            int x = a[i % n].x, j = i + 1;
            while (j < h + n && a[j % n].x == x)
                ++j;
            ans[x] = max(ans[x], at(j) - at(i - 1));
            i = j;
        }
    }
    for (int i = 1; i <= k; ++i)
        cout << ans[i] << (i == k ? '\n' : ' ');
}
