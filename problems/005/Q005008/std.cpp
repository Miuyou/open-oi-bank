#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int cnt = 0, sum = 0;
    for (int i = 1, j; i <= n; i = j)
    {
        j = i + 1;
        while (j <= n && a[j] == a[i])
            ++j;
        if (a[i - 1] < a[i] && a[j] < a[i])
        {
            ++cnt;
            sum += j - i;
        }
    }
    cout << cnt << " " << sum;
}
