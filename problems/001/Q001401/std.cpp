#include <bits/stdc++.h>
using namespace std;
int a[1000010];
int main()
{
    int n, id = 0, cnt = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (!cnt)
            id = a[i];
        if (a[i] == id)
            cnt++;
        else
            cnt--;
    }
    int tot = 0;
    if (cnt)
        for (int i = 1; i <= n; ++i)
            tot += a[i] == id;
    cout << (cnt ? id : 0) << " " << cnt << " " << (tot * 2 > n ? id : 0);
}
