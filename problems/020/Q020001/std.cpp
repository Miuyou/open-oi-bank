#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int l, r, p;
        cin >> l >> r >> p;
        long long s = 0;
        for_each(a + l, a + r + 1, [h = (a[l] + a[r]) / 2, &s](long long &x)
                 {
            if(x>h){
                s+=x-h;
                x=h;
            } });
        a[p] += s;
        cout << s << "\n";
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? '\n' : ' ');
}
