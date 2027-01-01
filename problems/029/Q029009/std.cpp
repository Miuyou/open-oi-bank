#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
char s[N];
int n, cnt[N];
void check(int l, int r, int d)
{
    int t = 0;
    while (l >= 1 && r <= n)
    {
        ++t;
        ++cnt[l];
        ++cnt[r];
        if (s[l] != s[r])
            break;
        ++d;
        --l;
        ++r;
    }
    cout << t << " " << d << "\n";
}
int main()
{
    cin >> (s + 1);
    n = int(strlen(s + 1));
    for (int i = 1; i <= n; ++i)
        check(i - 1, i + 1, 1);
    for (int i = 1; i < n; ++i)
        check(i, i + 1, 0);
    for (int i = 1; i <= n; ++i)
        cout << cnt[i] << (i == n ? '\n' : ' ');
}
