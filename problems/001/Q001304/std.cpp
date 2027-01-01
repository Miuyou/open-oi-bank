#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
char a[N], s[N];
int main()
{
    int b, n, len = 0, cnt = 0;
    cin >> b >> n;
    while (n--)
    {
        cin >> s;
        int t = strlen(s);
        if (len + t + (len != 0) >= b)
            continue;
        if (len)
            a[len++] = '-';
        strcpy(a + len, s);
        len += t;
        ++cnt;
    }
    cout << cnt << " " << b - len - 1 << "\n";
    if (cnt)
        cout << a;
    else
        cout << "EMPTY";
}
