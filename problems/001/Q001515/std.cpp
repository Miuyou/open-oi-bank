#include <bits/stdc++.h>
using namespace std;
int a[5010];
int main()
{
    int n, cnt = 0, sum = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, j = i - 1;
        cin >> x;
        while (j)
        {
            cnt++;
            if (a[j] <= x)
                break;
            a[j + 1] = a[j];
            j--;
            sum++;
        }
        a[j + 1] = x;
    }
    cout << cnt << " " << sum;
}
