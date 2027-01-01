#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Event
{
    int l, r, c;
} a[N];
int n;
bool cmp(Event x, Event y)
{
    return x.r < y.r;
}
int solve(int c)
{
    int ans = 0, last = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i].c == c && a[i].l >= last)
        {
            ++ans;
            last = a[i].r;
            c = 3 - c;
        }
    }
    return ans;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].l >> a[i].r >> a[i].c;
    sort(a + 1, a + n + 1, cmp);
    cout << max(solve(1), solve(2)) << "\n";
}
