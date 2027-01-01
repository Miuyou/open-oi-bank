#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        char op;
        int k;
        cin >> op >> k;
        int cnt = 0, pos[5];
        string fmt[5], arg[5];
        for (int i = 1; i <= k; ++i)
        {
            string f, a;
            cin >> f >> a;
            char v = a.back();
            string b = op == 'R' ? "&" : "";
            b += v;
            string g;
            if (v == 'i')
                g = "%d";
            else if (v == 'n')
                g = "%lld";
            else if (op == 'R')
                g = v == 'x' ? "%f" : "%lf";
            else
                g = f == "%lf" ? "%lf" : "%f";
            if (a != b || f != g)
            {
                ++cnt;
                pos[cnt] = i;
                fmt[cnt] = g;
                arg[cnt] = b;
            }
        }
        cout << cnt;
        for (int i = 1; i <= cnt; ++i)
            cout << " " << pos[i] << " " << fmt[i] << " " << arg[i];
        cout << "\n";
    }
}
