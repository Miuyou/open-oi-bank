#include <bits/stdc++.h>
using namespace std;
const int N = 6010;
int n, h, b[N], a[N], p[N];
void insert(int s[], int i, int c)
{
    for (int j = i; j > i - c; --j)
        s[j] = s[j - 1];
    s[i - c] = i;
}
bool check(int k)
{
    int t = 0, j = 0, last = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i];
        if (!x)
        {
            ++t;
            if (t == k)
                x = h;
            else
                x = a[++j];
        }
        if (i > 1 && b[i - 1] == b[i] && last > x)
            return false;
        last = x;
    }
    return true;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        if (c == -1)
            h = i;
        else if (!h)
            insert(a, i, c);
        else
            insert(p, i, c);
    }
    int ans = 0, mn = -1;
    for (int c = 0; c < h; ++c)
    {
        if (check(h - c))
        {
            if (!ans)
                mn = c;
            ++ans;
        }
    }
    cout << ans << " " << mn;
}
