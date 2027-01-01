#include <bits/stdc++.h>
using namespace std;
int main()
{
    string a, b;
    cin >> a >> b;
    int t = 0, cnt = 0, len = 0, ans = 0;
    int j = (int)b.size() - 1;
    for (int i = (int)a.size() - 1; i >= 0; --i)
    {
        int x = a[i] - '0' - t;
        int y = j >= 0 ? b[j--] - '0' : 0;
        t = x < y;
        if (t)
        {
            cnt++;
            len++;
            ans = max(ans, len);
        }
        else
            len = 0;
    }
    cout << cnt << " " << ans;
}
