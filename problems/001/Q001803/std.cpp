#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
struct node
{
    int l, r, id;
    bool operator<(const node &b) const
    {
        return l < b.l;
    }
} a[N];
int d[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i].l, &a[i].r);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1);
    int mx = INT_MIN, sec = INT_MIN, id = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [l, r, j] = a[i];
        if (mx < l)
        {
            s++;
            d[j]--;
        }
        else if (sec < l)
            d[id]++;
        if (r > mx)
        {
            sec = mx;
            mx = r;
            id = j;
        }
        else
            sec = max(sec, r);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", s + d[i], i == n ? '\n' : ' ');
}
