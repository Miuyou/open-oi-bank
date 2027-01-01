#include <bits/stdc++.h>
using namespace std;
int a[5010], cnt, sum;
void turn(int k)
{
    reverse(a + 1, a + k + 1);
    ++cnt;
    sum += k;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int m = n; m >= 2; --m)
    {
        int p = 1;
        for (int i = 2; i <= m; ++i)
            if (a[i] >= a[p])
                p = i;
        if (p == m)
            continue;
        if (p > 1)
            turn(p);
        turn(m);
    }
    cout << cnt << " " << sum;
}
