#include <bits/stdc++.h>
using namespace std;
int d[1000010];
int main()
{
    int n, mx = INT_MIN, mx2 = INT_MIN, id = 0, cnt = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (x > mx)
        {
            cnt++;
            d[i]--;
            mx2 = mx;
            mx = x;
            id = i;
        }
        else if (x > mx2)
        {
            d[id]++;
            mx2 = x;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << cnt + d[i] << " ";
}
