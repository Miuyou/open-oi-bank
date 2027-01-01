#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, ans = 0;
    cin >> n;
    while (n--)
    {
        string a, b;
        cin >> a >> b;
        bool wrong = false;
        for (int i = 0; i < 4; ++i)
            if (a[i] == '0' && b[i] == '1')
                wrong = true;
        if (!wrong && b != "0000")
            ans += (a == b ? 4 : 2);
    }
    cout << ans;
}
