#define _CRT_SECURE_NO_WARNINGS
#include <string>
#include <iostream>
#include <conio.h>
using namespace std;
using std::cout;
using std::endl;

typedef  struct
{
    long long id; //账号
    int deposit;//余额
    char code[100];//密码
    char name[100];//姓名
}account;
account scc1[100];//创建中国南方银行第一分行账户结构体集合
int acclcount = 0;
int i; char tempid[100]; int tempmoney = 0; char tempname[100];
void inputPassword(char* buf, int bufsize, bool show_asterisk = true) {
    if (bufsize <= 1) {
        if (bufsize == 1) buf[0] = '\0';
        return;
    }
    int pos = 0;
#ifdef _WIN32
    while (true) 
    {
        int ch = _getch(); // 不回显
        if (ch == '\r' || ch == '\n') { break; }
        else if (ch == 8 || ch == 127) 
        {
            if (pos > 0) 
            { pos--; cout << "\b \b"; }
        }
        else if (ch >= 32 && pos < bufsize - 1)
        {
            buf[pos++] = (char)ch;
            if (show_asterisk) cout << '*';
        }
    }
#endif
    buf[pos] = '\0';
    cout << endl;
}
void clear() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


void adtransactionrecord()
{ 
	char temp[256];
        FILE* f = fopen("bankrecode.txt", "r");
        if (f == NULL)return;
        while (fgets(temp, sizeof(temp), f) != NULL)
        {
            printf("%s", temp);
        }
        fclose(f);
    
}
void Stransactionrecord()
{
    time_t t;
    time(&t);
    char* time1 = ctime(&t);
    time1[strcspn(time1, "\r\n")] = '\0';
    char filename[100];
    sprintf(filename, "%sPersonalrecord.txt", tempid);
    FILE* j = fopen(filename, "a");
    if (j == NULL)return;
    if (tempmoney >= 0)
    {
        fprintf_s(j, "%s于%s存入金额%d\n", tempname,time1, tempmoney);
    }
    if (tempmoney < 0)
    {
        fprintf_s(j, "%s于%s取出金额%d\n", tempname, time1, 0-tempmoney);
    }
    fclose(j);
    FILE* k = fopen("bankrecode.txt", "a");
    if (k == NULL)return;
    if (tempmoney >= 0)
    {
        fprintf_s(k, "%s于%s存入金额%d\n", tempname, time1, tempmoney);
    }
    if (tempmoney < 0)
    {
        fprintf_s(k, "%s于%s取出金额%d\n", tempname, time1, 0 - tempmoney);
    }
    fclose(k);
}
void Rtransactionrecord()
{
    char line[100];
    char filename[100];
    sprintf(filename, "%sPersonalrecord.txt", tempid);
    FILE* j = fopen(filename, "r");
    if (j == NULL)return;
    while (fgets(line, sizeof(line), j) != NULL)
    {
        printf("%s", line);
    }
    fclose(j);
}
void viewalldeposit()
{
    int sum = 0;
    for (int j = 0; j < acclcount; j++)
    {  
        sum += scc1[j].deposit;
    }
    cout << "银行余额:" << sum << endl;
}
void viewallaccount()
{
    for (int j = 0; j < acclcount; j++)
    {
        cout<< "账户ID:" << scc1[i=j].id << "  账户姓名:" << scc1[j].name << "  账户余额:" << scc1[j].deposit << endl;
    }
}
void readFILE()
{
    FILE* fp = fopen("bankdata.txt", "r");
    if (fp == NULL) 
    {
        printf("系统打开失败！\n");
        return;
    }
    while (fscanf_s(fp, "%lld %d %s %s",
            &scc1[acclcount].id,
            &scc1[acclcount].deposit,
            scc1[acclcount].code, (unsigned)_countof(scc1[acclcount].code),
            scc1[acclcount].name, (unsigned)_countof(scc1[acclcount].name)) == 4)
        {
           
            acclcount++;
        }
        fclose(fp);
}
void saveFILE()
{
	FILE* fp = fopen("bankdata.txt", "w");
    for (int j = 0; j < acclcount; j++)
    {
        fprintf_s(fp, "%lld %d %s %s\n", scc1[j].id, scc1[j].deposit, scc1[j].code, scc1[j].name);

    }
    fclose(fp);
}
void Deleteaccount()
{
    for (int j = i; j < acclcount-1; j++)
    {
		scc1[j ] = scc1[j+1];
    }
    acclcount--;
    saveFILE();
	cout << "账户删除成功" << endl;
}
void Queryaccountinformation()
{
    cout << "账户ID:" << scc1[i].id << endl;
    cout << "账户姓名:" << scc1[i].name << endl;
	cout << "账户余额:" << scc1[i].deposit << endl;
}
int withdrawal()
{
    cout << "用户目前余额为:" << scc1[i].deposit << endl;
    int money;
    cout << " 请输入取出金额" << endl;
    cin >> money;
    if (scc1[i].deposit < money)
    {
        cout << " 余额不足，取款失败" << endl;
        return 0;
    }
    scc1[i].deposit -= money;
    tempmoney -= money;
    Stransactionrecord();
    tempmoney = 0;
    cout << "取款成功，当前余额为:" << scc1[i].deposit << endl;
    saveFILE();
    return 1;
}
void deposit()
{ 
    cout << "用户目前余额为:" << scc1[i].deposit << endl;
	int money;
    cout << " 请输入存入金额" << endl;
	cin >> money;
    scc1[i].deposit += money;
    tempmoney += money;
    Stransactionrecord();
    tempmoney = 0;
	cout << "存款成功，当前余额为:" << scc1[i].deposit << endl;
    saveFILE();
}
void Registeraccount()
{
    long long id;
    char code[100];
    char name[100]; 
    clear();
    cout << "请输入用户姓名:" << endl;
    fgets(name,100,stdin);
    cout<<"请输入账户ID:"<<endl;
    cin >> id;
    for (int j = 0; j < acclcount; j++)
    {
        if (id==scc1[j].id)
        {
            cout << "该ID已被注册" << endl;
            return;
        }
    }
    //防止ID重复
    cout << "请输入账户密码:" << endl;
    clear();
    inputPassword(code, 100, true);
    code[strcspn(code, "\r\n")] = '\0'; 
    scc1[acclcount].id= id;
    strcpy_s(scc1[acclcount].code, sizeof(scc1[acclcount].code), code);
    strcpy_s(scc1[acclcount].name, sizeof(scc1[acclcount].name), name);
    cout << "恭喜你，用户注册成功" << endl;
    acclcount++;
    saveFILE();
}
void transfer()
{
    time_t t;
    time(&t);
    char* time1 = ctime(&t);
    time1[strcspn(time1, "\r\n")] = '\0';
    cout << "账户余额:" << scc1[i].deposit << endl;
    cout << "请输入您转账对象的ID:" << endl;
    long long transferid;
    cin >> transferid;
    for (int j=0; j < acclcount; j++)
    {
        if (transferid == scc1[j].id)
        {
            int money;
            char filename[100];
            char filename2[100];
            cout << "请输入转账金额:" << endl;
            cin >> money;
            if(money<=0)
            {
                cout << "转账金额必须大于0，转账失败" << endl;
                return;
			}
            if (scc1[i].deposit < money)
            {
                cout << " 余额不足，转账失败" << endl;
            }
            else if (transferid == scc1[i].id)
            {
                cout << "不能向自己转账" << endl;
                return;
            }
            else if (j == acclcount - 1 && transferid != scc1[j].id)
            {
                cout << "该账户ID不存在，转账失败" << endl;
                return;
            }
            else
            {
                char left[256];
                scc1[j].deposit += money;
                scc1[i].deposit -= money;
				clear();
                cout << "请输入你的留言：" << endl;
                fgets(left, 256, stdin);
                left[strcspn(left, "\r\n")] = '\0';
                cout << " 转账成功,您向" << scc1[j].name << "账户转入" << money << "元，目前您的余额为" << scc1[i].deposit << endl;
                FILE* k = fopen("bankrecode.txt", "a");
                if (k == NULL)return;
                fprintf_s(k, "%s于%s向%s存入金额%d\n", scc1[i].name, scc1[j].name, time1, money);
                fclose(k);
                sprintf(tempid, "%lld", scc1[i].id);
                sprintf(filename, "%sPersonalrecord.txt", tempid);
                sprintf(tempid, "%lld", scc1[j].id);
                sprintf(filename2, "%sPersonalrecord.txt", tempid);
                FILE* t = fopen(filename, "a");
                if (t == NULL)return;
                fprintf_s(t, "%s于%s向%s转入金额%d\n", scc1[i].name, scc1[j].name, time1, money);
                fclose(t);
                FILE* l = fopen(filename2, "a");
                if (l == NULL)return;
                fprintf_s(l, "%s于%s向你转入金额%d,并留言道：%s\n", scc1[i].name, time1, money, left);
                fclose(l);
            }
            
        }
    }
    saveFILE();
}
int UserServiceInterface()
{
    while (1)
    {
        cout << "1.存款 " << endl;
        cout << "2.取款 " << endl;
        cout << "3.查询账户信息 " << endl;
        cout << "4.查询交易记录 " << endl;
        cout << "5.转账系统 " << endl;
        cout << "0.退出系统： " << endl;
        cout << "================================================= " << endl;
        cout << "请输入你的需要的服务： " << endl;
        int i;
        cin >> i;
        switch (i)
        {
        case 1:
            deposit();
            break;
        case 2:
            withdrawal();
            break;
        case 3:
            Queryaccountinformation();
            break;
        case 4:
            Rtransactionrecord();
            break;
        case 5:
            transfer();
            break;
        case 0:
            cout << "谢谢使用，再见" << endl;
            char tempid[] = "0";
            i = 0;
            return 0;
        }
    }
    return 1;
}
int admininsterface()
{
    int a;
    cout << "1.删除账户" << endl;
    cout << "2.查看所有账户" << endl;
    cout << "3.查看银行总存款" << endl;
    cout << "4.查看所有转账记录" << endl;
    cout << "0.退出系统： " << endl;
    cout << "================================================= " << endl;
    cout << "请输入你需要进行的操作" << endl;
    cin >> a;
    switch (a)
    {
    case 1:
        Deleteaccount();
        break;
    case 2:
        viewallaccount();
        break;
    case 3:
        viewalldeposit();
        break;
    case 4:
        adtransactionrecord();
        break;
    case 0:
        cout << "谢谢使用，再见" << endl;
        return 0;
        break;
    }
    return 1;
}
void loginadmin()
{
    char code[100];
    char codeofa[100] = "5201314";
    cout << "请输入管理员密码：" << endl;
    clear();
    inputPassword(code, 100, true);
    code[strcspn(code, "\r\n")] = '\0';
    if (strcmp(code, codeofa) == 0)
    {
        cout << "================================================= " << endl;
        printf("\n  登录成功，欢迎使用中国南方银行管理员系统\n");
        cout << "================================================= " << endl;
        while (admininsterface() == 1)
        {

        }
    }
    else
    {
        cout << "密码错误，进入失败" << endl;
        return;
    }
}
void loginaccount()
{
    long long id;
    char code[100];
    cout << "请输入账户ID:" << endl;
    cin >> id;
    for (i = 0; i < acclcount; i++)
    {
        if (id == scc1[i].id)
        {
            break;
        }
        if (i == acclcount)
        {
            cout << "该ID不存在，请注册新用户" << endl;
            return;
        }
    }
    cout << "请输入用户密码：" << endl;
    clear();
    inputPassword(code, 100, true);
    code[strcspn(code, "\r\n")] = '\0';
    if (strcmp(code, scc1[i].code) == 0)
    {
        sprintf(tempid, "%lld", scc1[i].id);
        strcpy(tempname,scc1[i].name);
        tempname[strcspn(tempname, "\r\n")] = '\0';
        scc1[i].name[strcspn(scc1[i].name, "\r\n")] = '\0';
        cout << "================================================= " << endl;
        printf("\n     登录成功，欢迎%s使用中国南方银行\n", scc1[i].name);
        cout << "================================================= " << endl;

        while (UserServiceInterface() == 1)
        {
        }
    }
    else
    {
        cout << "密码错误，登录失败" << endl;
        return;
    }
}
int menu()
{
    cout << "================================================= " << endl;
    cout << "              欢迎使用中国南方银行              " << endl;
    cout << "================================================= " << endl;
    cout << "1.注册新账户 " << endl;
    cout << "2.登录账户 " << endl;
	cout << "3.管理员入口" << endl;
    cout << "0.退出系统并保存 " << endl;
    cout << "请输入你的选择： " << endl;
    int i;
    cin >> i;
    switch (i)
    {
    case 1:
        Registeraccount();
        break;
    case 2:
        loginaccount();
        break;
    case 3:
        loginadmin();
        break;
    case 0:
        cout << "谢谢使用，再见" << endl;
        return 0;
    }
    return 1;
}
int main()
{
    readFILE();
    while (menu() == 1)
    {
    }
    saveFILE(); 
}

