#include<iostream>
#include<string>
#include<vector>
#define MAX 100

using namespace std;

//设计通讯录联系人
struct person {
	//姓名
	string m_name;
	//性别    1  男  2 女
	int m_sex;
	//年龄
	int m_age;
	//电话号码
	string m_phone;
	//家庭住址
	string m_addr;
};
//设计通讯录结构体
struct Addressbooks {
	//通讯录保存的联系人的数组
	struct person personArray[MAX];
	//通讯录当前记录联系人的个数
	int m_size;
};
//菜单
void showmenu() {
	std::cout << "**************************" << endl;
	std::cout << "*****  1.添加联系人  *****" << endl;
	std::cout << "*****  2.显示联系人  *****" << endl;
	std::cout << "*****  3.删除联系人  *****" << endl;
	std::cout << "*****  4.查找联系人  *****" << endl;
	//std::cout << "*****  5.修改联系人  *****" << endl;
	std::cout << "*****  5.清空联系人  *****" << endl;
	std::cout << "*****  0.退出通讯录  *****" << endl;
	std::cout << "**************************" << endl;
	std::cout << "\n" << endl;
}
void addperson(Addressbooks* abs) {//添加联系人
	if (abs->m_size == MAX) {
		std::cout << "通讯录已满，无法添加！" << endl;
		return;
	}
	else {
		//添加联系人
		std::cout << "请输入姓名!" << endl;//姓名
		string name;
		cin >> name;
		abs->personArray[abs->m_size].m_name = name;
		std::cout << "请输入年龄!" << endl;//年龄
		int age=0;
		cin >> age;
		abs->personArray[abs->m_size].m_age = age;
		std::cout << "请输入性别! 1代表男，2代表女" << endl;//性别
		int sex = 0;

		while (true) {
			cin >> sex;
			if (sex == 1 || sex == 2) {
				abs->personArray[abs->m_size].m_sex = sex;
				break;
			}
			else
				std::cout << "输入错误，请重新输入！" << endl;

		}

		std::cout << "请输入电话!" << endl;//电话
		string phone;
		cin >> phone;
		abs->personArray[abs->m_size].m_phone = phone;

		std::cout << "请输入家庭住址!" << endl;//家庭住址
		string addr;
		cin >> addr;
		abs->personArray[abs->m_size].m_addr = addr;
		//更新人数
		abs->m_size++;

		cout << "添加成功！" << endl;
		system("pause");
		system("cls");//清屏
	}
}

void showperson(Addressbooks*abs) {//显示所以联系人
	//判断人数是否为0
	if (abs->m_size == 0) {
		cout << "当前记录为空！" << endl;
	}
	else {
		for (int i = 0; i < abs->m_size; i++) {
			cout << "姓名： " << abs->personArray[i].m_name << "\t";
				cout<<"年龄： " << abs->personArray[i].m_age  << "\t";
				cout<<"性别： " << (abs->personArray[i].m_sex == 1 ? "男" : "女" )<< "\t";
				cout<<"电话： " << abs->personArray[i].m_phone << "\t";
				cout<<"家庭住址： " << abs->personArray[i].m_addr << endl;
		}
	}
	system("pause");
	system("cls");//清屏
}

int isexist_name(Addressbooks* abs, string name) {//按姓名检查是否存在联系人
	for (int i = 0; i < abs->m_size; i++) {
		if (abs->personArray[i].m_name == name)
			return i;
	}
	return -1;

}
vector<int> isexist_age(Addressbooks* abs, int age) {//按年龄检查是否存在联系人
	vector<int>arr;
	for (int i = 0; i < abs->m_size; i++) {
		if (abs->personArray[i].m_age == age)
			arr.push_back(i);
	}
	return arr;
}
vector<int> isexist_sex(Addressbooks* abs, int sex) {//按性别检查是否存在联系人
	vector<int>arr;
	for (int i = 0; i < abs->m_size; i++) {
		if (abs->personArray[i].m_sex == sex)
			arr.push_back(i);
	}
	return arr;
}
int isexist_phone(Addressbooks* abs, string phone) {//按电话号码检查是否存在联系人
	for (int i = 0; i < abs->m_size; i++) {
		if (abs->personArray[i].m_name == phone)
			return i;
	}
	return -1;
}
vector<int> isexist_addr(Addressbooks* abs, string addr) {//按家庭住址检查是否存在联系人
	vector<int> ret;
	for (int i = 0; i < abs->m_size; i++) {
		if (abs->personArray[i].m_addr == addr)
			ret.push_back(i);
	}
	return ret;
}



void deleteperson(Addressbooks* abs) {//删除联系人
	cout << "请输入删除人的姓名!" << endl;
	string name;
	cin >> name;
	int ret = isexist_name(abs, name);
	if (ret == -1)
		cout << "查无此人,无法删除！" << endl;
	else {//数据前移
		for (int i = ret; i < abs->m_size; i++) {
			abs->personArray[i] = abs->personArray[i + 1];
		}
		abs->m_size--;
		cout << "删除成功！" << endl;
	}
	system("pause");
	system("cls");//清屏
}

void findperson(Addressbooks* abs) {//查找联系人
	cout << "*********************************" << endl;
	cout << "*****  请输入所想查找方式！ *****" << endl;
	cout << "*****  1.按姓名查找         *****" << endl;
	cout << "*****  2.按年龄查找         *****" << endl;
	cout << "*****  3.按性别查找         *****" << endl;
	cout << "*****  4.按电话查找         *****" << endl;
	cout << "*****  5.按家庭住址查找     *****" << endl;
	cout << "*********************************" << endl;

	int select = 0;//选择数字
	cin >>select;
	system("cls");//清屏

	switch (select) {
	case 1: {//姓名
		cout << "请输入查找人姓名！" << endl;
		string name;
		cin >> name;
		int ret = isexist_name(abs, name);
		if (ret == -1)
			cout << "查无此人！" << endl;
		else {//显示查找人信息
			cout << "姓名： " << abs->personArray[ret].m_name << "\t";
			cout << "年龄： " << abs->personArray[ret].m_age << "\t";
			cout << "性别： " << (abs->personArray[ret].m_sex == 1 ? "男" : "女") << "\t";
			cout << "电话： " << abs->personArray[ret].m_phone << "\t";
			cout << "家庭住址： " << abs->personArray[ret].m_addr << endl;
		}
		system("pause");
		system("cls");//清屏
	}
		  break;
	case 2: {//年龄
		cout << "请输入查找人年龄！" << endl;
		int age;
		cin >> age;
		vector<int>ret = isexist_age(abs, age);
		if (ret.empty())
			cout << "该年龄段的联系人未查询到！" << endl;
		else {//显示查找人信息
			for (int i:ret) {
				{
					cout << "姓名： " << abs->personArray[i].m_name << "\t";
					cout << "年龄： " << abs->personArray[i].m_age << "\t";
					cout << "性别： " << (abs->personArray[i].m_sex == 1 ? "男" : "女") << "\t";
					cout << "电话： " << abs->personArray[i].m_phone << "\t";
					cout << "家庭住址： " << abs->personArray[i].m_addr << endl;
				}
			}
		}
		system("pause");
		system("cls");//清屏
	}
		  break;
	case 3:{//性别
	
		cout << "请输入查找人性别！" << endl;
		int sex;
		cin >> sex;
		vector<int> ret = isexist_sex(abs, sex);
		if (ret.empty())
			cout << "全是人妖！" << endl;
		else {//显示查找人信息
			for (int i : ret) {
				{
					cout << "姓名： " << abs->personArray[i].m_name << "\t";
					cout << "年龄： " << abs->personArray[i].m_age << "\t";
					cout << "性别： " << (abs->personArray[i].m_sex == 1 ? "男" : "女") << "\t";
					cout << "电话： " << abs->personArray[i].m_phone << "\t";
					cout << "家庭住址： " << abs->personArray[i].m_addr << endl;
				}
			}
		}
		system("pause");
		system("cls");//清屏
	}
		break;
	case 4://电话
	{
		cout << "请输入查找人电话！" << endl;
		string phone;
		cin >> phone;
		int ret = isexist_phone(abs, phone);
		if (ret == -1)
			cout << "该电话为查询到！" << endl;
		else {//显示查找人信息
			cout << "姓名： " << abs->personArray[ret].m_name << "\t";
			cout << "年龄： " << abs->personArray[ret].m_age << "\t";
			cout << "性别： " << (abs->personArray[ret].m_sex == 1 ? "男" : "女") << "\t";
			cout << "电话： " << abs->personArray[ret].m_phone << "\t";
			cout << "家庭住址： " << abs->personArray[ret].m_addr << endl;
		}
		system("pause");
		system("cls");//清屏
	}
		break;
	case 5://家庭住址
	{
		cout << "请输入查找人家庭住址!" << endl;
		string addr;
		cin >> addr;
		vector<int> ret = isexist_addr(abs, addr);
		if (ret.empty())
			cout << "未查询到此地址！" << endl;
		else {//显示查找人信息
			for (int i:ret) {
				{
					cout << "姓名： " << abs->personArray[i].m_name << "\t";
					cout << "年龄： " << abs->personArray[i].m_age << "\t";
					cout << "性别： " << (abs->personArray[i].m_sex == 1 ? "男" : "女") << "\t";
					cout << "电话： " << abs->personArray[i].m_phone << "\t";
					cout << "家庭住址： " << abs->personArray[i].m_addr << endl;
				}
			}
		}
		system("pause");
		system("cls");//清屏
	}
		break;
	}
	
}

void cleanperson(Addressbooks* abs) {
	abs->m_size = 0;
	cout << "通讯录已清空！" << endl;
	system("pause");
	system("cls");//清屏
}
int main() {
	int select = 0;//选择的数字
	
	Addressbooks abs;//创建通讯录结构体变量
	abs.m_size = 0;//初始化
	while (true) {
		//调用菜单
		showmenu();
		cout << "请选择所需选项！" << endl;
		cin >> select;
		switch (select) {
		case 1:// 1.添加联系人
			system("cls");//清屏
			addperson(&abs);
		
			break;
		case 2://2.显示联系人
			system("cls");//清屏
			showperson(&abs);
			
			break;
			
		case 3://3.删除联系人
			system("cls");//清屏
		deleteperson(&abs);
		
			break;
		case 4://4.查找联系人
			system("cls");//清屏
			findperson(&abs);

			break;
		//case 5://5.修改联系人
		//	system("cls");//清屏
		//	modifyperson(&abs);
		//	break;
		//	
		case 5: //5.清空联系人
			cleanperson(&abs);
			//system("cls");//清屏
			break;
		case 0://0.退出通讯录
			cout << "欢迎下次使用！" << endl;
			//system("cls");//清屏
			system("pause");
			return 0;
			break;
		default:
			
			cout << "输入错误，请重新输入！" << endl;
			
			break;
		}
	}

	system("pause");
	return 0;
}



