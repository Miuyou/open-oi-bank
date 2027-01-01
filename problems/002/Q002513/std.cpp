#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
string s[N];
int a[N], b[N], cnt[10];
int main()
{
    int n, d, t;
    cin >> n >> d >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        a[i] = i;
    }
    for (int j = d - 1; j >= d - t; --j)
    {
        fill(cnt, cnt + 10, 0);
        for (int i = 1; i <= n; ++i)
            cnt[s[a[i]][j] - '0']++;
        for (int i = 1; i < 10; ++i)
            cnt[i] += cnt[i - 1];
        for (int i = n; i; --i)
            b[cnt[s[a[i]][j] - '0']--] = a[i];
        copy(b + 1, b + n + 1, a + 1);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", a[i]);
    }
}
