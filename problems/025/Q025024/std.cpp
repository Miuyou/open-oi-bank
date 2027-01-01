#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int m, s[N];
struct Book
{
    int h, w, id;
    bool operator<(const Book &b) const
    {
        if (h != b.h)
            return h < b.h;
        return id < b.id;
    }
} a[N];

void work(int l, int r)
{
    if (l == r)
    {
        long long sum = 0;
        for (int i = s[l - 1] + 1; i <= s[r]; ++i)
            sum += a[i].w;
        cout << sum << (l == m ? '\n' : ' ');
        return;
    }
    int t = (l + r) / 2;
    nth_element(a + s[l - 1] + 1, a + s[t] + 1, a + s[r] + 1);
    work(l, t);
    work(t + 1, r);
}

int main()
{
    int n;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].h >> a[i].w;
        a[i].id = i;
    }
    work(1, m);
}
