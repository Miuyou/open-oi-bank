#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
int main()
{
    int n;
    cin >> n;
    int s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s ^= a[i];
    }
    int cnt = 0, pos = 0, take = 0;
    for (int i = 1; i <= n; ++i)
    {
        int y = a[i] ^ s;
        if (y < a[i])
        {
            ++cnt;
            if (!pos || a[i] - y < take)
            {
                pos = i;
                take = a[i] - y;
            }
        }
    }
    cout << cnt << " " << pos << " " << take;
}
