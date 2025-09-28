
#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <ctime>
using namespace std;


string Patients_File = "Patients.txt";
string Doctors_File = "Doctors.txt";
string Appointments_File = "Appointments.txt";



struct Patient
{
	string PatientID;
	string Name;
	int Age;
	string Phone;
	string DoctorID; // ده اللي يربط بالمفتاح الأساسي بتاع الدكتور
	bool MarkForDelete = false; // علامة للحذف

};

struct Doctor
{
	string DoctorID;
	string Name;
	string Specialization;
	string Phone;
	bool MarkForDelete = false;
};

struct Appointment
{
	string AppointmentID;  // رقم تعريف الموعد
	string DoctorID;       // بيربط الموعد بالدكتور اللي حجزه
	string PatientID;      // بيربط الموعد بالمريض اللي حجزه
	string Date;           // تاريخ الموعد (YYYY-MM-DD)
	string StartTime;      // بداية وقت متاح للدكتور - مثلاً 09:00
	string EndTime;        // نهاية وقت متاح للدكتور - مثلاً 12:00
	string Time;           // الوقت اللي المريض اختاره للحجز داخل الفترة - مثلاً 10:30
	string Status;         // "Available" or "Booked"
	bool MarkForDelete = false;  
};




//- Patient - //
bool Search_Patient(string PatientID, vector<Patient>& vPatient)
{
	for (Patient& p : vPatient)
	{
		if (PatientID == p.PatientID)
		{
			return true;
		}
	}
	return false;
}
void Print_Patient_card(Patient p)
{
	cout << "-----------------------------------" << endl;
	cout << "          Patient Card             " << endl;
	cout << "-----------------------------------" << endl;

	cout << " Patient ID   : " << p.PatientID << endl;
	cout << " Name         : " << p.Name << endl;
	cout << " Age          : " << p.Age << endl;
	cout << " Phone        : " << p.Phone << endl;
	cout << " Doctor ID    : " << p.DoctorID << endl;

	cout << "-----------------------------------" << endl;
}


vector<string> Split(string Text, string delimiter = "|")
{
	vector <string> vPatient;
	int pos = 0;
	string words;

	while ((pos = Text.find(delimiter)) != string::npos)
	{
		words = Text.substr(0, pos);   // الجزء قبل delimiter

		vPatient.push_back(words);      // خزنه في vector

		Text.erase(0, pos + delimiter.length()); // احذف الجزء اللي اتاخد
	}

	// آخر جزء بعد آخر delimiter
	vPatient.push_back(Text);

	return vPatient;
}
Patient Convert_PatientRecord(string Line)
{
	Patient p;
	vector<string> s1 = Split(Line, "|");

	p.PatientID = s1[0];
	p.Name = s1[1];
	p.Age = stoi(s1[2]);
	p.Phone = s1[3];
	p.DoctorID = s1[4];

	return p;
}
vector<Patient>Read_PatientFile(string Patients_File, vector<Patient>& vPatient)
{
	fstream myfile;
	string Line;

	myfile.open(Patients_File, ios::in);

	if (myfile.is_open())
	{
		while (getline(myfile, Line)) // اقرأ كل سطر
		{
			vPatient.push_back(Convert_PatientRecord(Line)); // حول السطر لمريض
		}
	}
	myfile.close();

	return vPatient;
}


string ConvertPatient_Line(Patient p)
{
	string s;
	string sep = "|";

	s += p.PatientID + sep;
	s += p.Name + sep;
	s += to_string(p.Age) + sep;
	s += p.Phone + sep;
	s += p.DoctorID;

	return s;
}
void Write_PatientFile(string Patients_File, vector<Patient>& vPatient)
{
	fstream myfile;

	myfile.open(Patients_File, ios::out);

	if (myfile.is_open())
	{
		for (Patient& p : vPatient)
		{
			if (p.MarkForDelete == false)
			{
				myfile << ConvertPatient_Line(p) << endl;
			}
		}
	}
	myfile.close();
}


//
bool search_Doctor(string ID, vector<Doctor>& vDoctor)
{
	for (Doctor& d : vDoctor)
	{
		if (d.DoctorID == ID)
		{
			return true;
		}
	}
	return false;
}

vector<Patient>Add_Patient(vector<Patient>& vPatient, vector<Doctor>& vDoctor)
{
	char more = ' ';

	do
	{
		Patient p;  // لوكانت برا اللوب يبقى نفس المريض يتعدل ويتكرر و النتيجة غلط.
		do
		{
			cout << "please Enter Patient ID : ";
			cin >> p.PatientID;

			if (Search_Patient(p.PatientID, vPatient))

				cout << "PatientID is found! Try again.\n";

		} while (Search_Patient(p.PatientID, vPatient));

		cin.ignore(); // علشان يمسح المسافه المتبقيه من البفر

		cout << "please Enter Name : ";
		getline(cin, p.Name);

		cout << "please Enter Age : ";
		cin >> p.Age;

		cout << "please Enter Phone : ";
		cin >> p.Phone;

		do
		{
			cout << "please Enter Doctor ID : ";
			cin >> p.DoctorID;

			if (!search_Doctor(p.DoctorID, vDoctor)) //نتأكد ان الدكتور موجود
			{
				cout << "DoctorID is NOT Found! Enter Another DoctorID.\n";
			}
		} while (!search_Doctor(p.DoctorID, vDoctor));



		vPatient.push_back(p); //  سجل البيانات
		cout << "Patient added successfully!\n";


		cout << "Are you want Add More  Y/N ? ";
		cin >> more;

	} while (tolower(more) == 'y');


	Write_PatientFile(Patients_File, vPatient); // يكتب بعد ما يخلص كل الإضافات

	return vPatient;
}

vector<Patient> Update_Patient(vector<Patient>& vPatient, vector<Doctor>& vDoctor)
{
	string ID;
	bool found = false;


	cout << "Please Enter Patient ID: ";
	cin >> ID;
	
	for (Patient& p : vPatient)
	{
		if (p.PatientID == ID && !p.MarkForDelete)
		{
			found = true;

			Print_Patient_card(p); // print card before update


			cin.ignore(); // علشان يمسح المسافه المتبقيه من البفر
			cout << "Enter New Name: ";
			getline(cin, p.Name);

			cout << "Enter New Age: ";
			cin >> p.Age;

			cout << "Enter New Phone: ";
			cin >> p.Phone;

			do
			{
				cout << "please Enter Doctor ID : "; //عشان نتأكد ان الدكتور موجود
				cin >> p.DoctorID;

				if (!search_Doctor(p.DoctorID, vDoctor))
				{
					cout << "DoctorID is NOT Found! Enter Another DoctorID.\n";
				}
			} while (!search_Doctor(p.DoctorID, vDoctor));


			cout << "\n Patient Updated successfully!\n";
			break;
		}
	}

	if (!found)
	{
		cout << "Patient with ID (" << ID << ") not found! \n";
	}

	Write_PatientFile(Patients_File, vPatient);
	return vPatient;
}

vector<Patient> Delete_Patient(vector<Patient>& vPatient)
{
	string ID;
	cout << "Please Enter Patient ID: ";
	cin >> ID;

	for (Patient& p : vPatient)
	{
		if (p.PatientID == ID && !p.MarkForDelete)
		{
			Print_Patient_card(p); // print card before Delete

			p.MarkForDelete = true;

			cout << "\n Patient Deleted Successfully!\n";

			Write_PatientFile(Patients_File, vPatient);

			return vPatient;
		}
	}
	cout << "Patient with ID (" << ID << ") not found! \n";
	return vPatient;
}


void Find_PatientByID(vector<Patient>& vPatient)
{
	string id;
	bool found = false;

	cout << "Please Enter Patient ID: ";
	cin >> id;

	for (Patient& p : vPatient)
	{
		if (p.PatientID == id && !p.MarkForDelete)
		{
			Print_Patient_card(p);
			found = true;

			break;
		}
	}
	if (!found)
	{
		cout << "Patient with ID (" << id << ") not found!\n";
	}
}

void Show_AllPatients(vector<Patient>& vPatient)
{
	cout << left
		<< setw(12) << "PatientID" << "|"
		<< setw(22) << "Name" << "|"
		<< setw(6) << "Age" << "|"
		<< setw(15) << "Phone" << "|"
		<< setw(12) << "DoctorID"
		<< endl;

	cout << string(70, '-') << endl;

	for (Patient& p : vPatient)
	{
		if (!p.MarkForDelete)
		{
			cout << left
				<< setw(12) << p.PatientID << "|"
				<< setw(22) << p.Name << "|"
				<< setw(6) << p.Age << "|"
				<< setw(15) << p.Phone << "|"
				<< setw(12) << p.DoctorID
				<< endl;
		}
	}
}


//- Doctor - //

void Print_Doctor_card(Doctor d)
{
	cout << "-----------------------------------" << endl;
	cout << "          Doctor Card             " << endl;
	cout << "-----------------------------------" << endl;

	cout << " Doctor ID      : " << d.DoctorID << endl;
	cout << " Name           : " << d.Name << endl;
	cout << " Specialization : " << d.Specialization << endl;
	cout << " Phone          : " << d.Phone << endl;

	cout << "-----------------------------------" << endl;
}


Doctor Convert_DoctorRecord(string Line)
{
	Doctor d;
	vector<string>s2 = Split(Line, "|");

	d.DoctorID = s2[0];
	d.Name = s2[1];
	d.Specialization = s2[2];
	d.Phone = s2[3];

	return d;
}
vector<Doctor>Read_DoctorFile(string Doctors_File, vector<Doctor>& vDoctor)
{
	fstream myfile;
	string Line;

	myfile.open(Doctors_File, ios::in);

	if (myfile.is_open())
	{
		while (getline(myfile, Line))
		{
			vDoctor.push_back(Convert_DoctorRecord(Line));
		}
	}
	myfile.close();

	return vDoctor;
}


string Convert_DoctorLine(Doctor d)
{
	string s2;
	string sep = "|";

	s2 += d.DoctorID + sep;
	s2 += d.Name + sep;
	s2 += d.Specialization + sep;
	s2 += d.Phone;

	return s2;
}
void Write_DoctorFile(string Doctors_File, vector<Doctor>& vDoctor)
{
	fstream myfile;

	myfile.open(Doctors_File, ios::out);

	if (myfile.is_open())
	{
		for (Doctor& d : vDoctor)
		{
			if (d.MarkForDelete == false)
			{
				myfile << Convert_DoctorLine(d) << endl;
			}
		}
	}
	myfile.close();
}


vector<Doctor>Add_Doctor(vector<Doctor>& vDoctor)
{
	char more = ' ';

	do
	{
		Doctor d; // عشان ف كل مره يعمل اوبجكت جديد

		do
		{
			cout << "please Enter DoctorID :";
			cin >> d.DoctorID;
			if (search_Doctor(d.DoctorID, vDoctor))
			{
				cout << "DoctorID is found! Try again.\n";
			}
		} while (search_Doctor(d.DoctorID, vDoctor));

		cin.ignore(); // علشان يمسح المسافه المتبقيه من البفر

		cout << "please Enter Doctor Name :";
		getline(cin, d.Name);

		cout << "please Enter Doctor Specialization :";
		getline(cin, d.Specialization);

		cout << "please Enter Doctor Phone :";
		cin >> d.Phone;

		vDoctor.push_back(d);
		cout << "Doctor added successfully!\n";


		cout << "Are you want Add More  Y/N ? ";
		cin >> more;

	} while (tolower(more) == 'y');


	Write_DoctorFile(Doctors_File, vDoctor);
	return vDoctor;
}

vector<Doctor>Update_Doctor(vector<Doctor>& vDoctor)
{
	string ID;

	cout << "Enter Doctor ID to Update : ";
	cin >> ID;

	for (Doctor& d : vDoctor)
	{
		if (ID == d.DoctorID && !d.MarkForDelete)
		{
			Print_Doctor_card(d);

			cin.ignore(); // علشان يمسح المسافه المتبقيه من البفر

			cout << "Enter New Doctor Name:";
			getline(cin, d.Name);

			cout << "Enter New Doctor Specialization :";
			getline(cin, d.Specialization);

			cout << "Enter New Doctor Phone :";
			cin >> d.Phone;


			cout << "\n Doctor Updated successfully!\n";
			Write_DoctorFile(Doctors_File, vDoctor);

			return vDoctor;
		}
	}
	cout << "Doctor NOT Found!\n";

	return vDoctor;
}

vector<Doctor>Delete_Doctor(vector<Doctor>& vDoctor)
{
	string ID;

	cout << "Please Enter Doctor ID: ";
	cin >> ID;

	for (Doctor& d : vDoctor)
	{
		if (d.DoctorID == ID && !d.MarkForDelete)
		{
			Print_Doctor_card(d);

			d.MarkForDelete = true;


			Write_DoctorFile(Doctors_File, vDoctor);
			cout << "Delete is Sucesfully";

			return vDoctor;
		}
	}
	cout << "Doctor with ID (" << ID << ") not found! \n";
	return vDoctor;
}

void Find_DoctorByID(vector<Doctor>& vDoctor)
{
	string id;
	bool found = false;

	cout << "Please Enter Doctor ID: ";
	cin >> id;

	for (Doctor& d : vDoctor)
	{
		if (d.DoctorID == id && !d.MarkForDelete)
		{
			Print_Doctor_card(d);
			found = true;

			break;
		}
	}
	if (!found)
	{
		cout << "Doctor with ID (" << id << ") not found!\n";
	}
}

void Show_AllDoctors(vector<Doctor>& vDoctor)
{
	cout << left
		<< setw(12) << "DoctorID" << "|"
		<< setw(22) << "Name" << "|"
		<< setw(22) << "Specialization" << "|"
		<< setw(15) << "Phone"
		<< endl;

	cout << string(75, '-') << endl;

	for (Doctor& d : vDoctor)
	{
		if (!d.MarkForDelete)
		{
			cout << left
				<< setw(12) << d.DoctorID << "|"
				<< setw(22) << d.Name << "|"
				<< setw(22) << d.Specialization << "|"
				<< setw(15) << d.Phone
				<< endl;
		}
	}
}


// - Appointment - //

string Convert_AppointmentLine(Appointment a)
{
	string sep = "|";
	string line = a.AppointmentID + sep
		+ a.DoctorID + sep
		+ a.Date + sep
		+ a.StartTime + sep
		+ a.EndTime + sep
		+ a.Time + sep
	    + a.Status + sep
		+ a.PatientID;

	return line;
}
void Write_AppointmentFile(string filename, vector<Appointment>& vApp)
{
	fstream myfile(filename, ios::out);

	if (myfile.is_open())
	{
		for (Appointment& a : vApp)
		{
			if (!a.MarkForDelete)
			{
				myfile << Convert_AppointmentLine(a) << endl;
			}
		}
		myfile.close();
	}
}


Appointment Convert_AppointmentRecord(string line)
{
	vector<string> parts = Split(line, "|");
	Appointment a;

	a.AppointmentID = parts[0];
	a.DoctorID = parts[1];
	a.Date = parts[3];
	a.StartTime = parts[4];
	a.EndTime = parts[5];
	a.Time = parts[6];
	a.Status = parts[6];
	a.PatientID = parts[2];

	return a;
}
vector<Appointment> Read_AppointmentFile(string filename, vector<Appointment>& vApp)
{
	fstream myfile(filename, ios::in);
	string line;

	if (myfile.is_open())
	{
		while (getline(myfile, line))
		{
			vApp.push_back(Convert_AppointmentRecord(line));
		}
		myfile.close();
	}
	return vApp;
}


/* vector<Appointment> Add_Doctor_Appointment(vector<Doctor>& vDoctor, vector<Appointment>& vApp)
{
	Appointment a;
	
	cout << "Enter Appointment ID: ";
	cin >> a.AppointmentID;

	do
	{
		cout << "Enter Doctor ID: ";
		cin >> a.DoctorID;
		
		if (!search_Doctor(a.DoctorID, vDoctor)) //نتأكد ان الدكتور موجود اصلا
		{
			cout << "Doctor ID NOT Found! Please Try Again.\n";
		}
	}
	while (!search_Doctor(a.DoctorID, vDoctor));

	cout << "Enter Date (YYYY-MM-DD): ";
	cin >> a.Date;

	cout << "Enter Start Time (HH:MM): ";
	cin >> a.StartTime;

	cout << "Enter End Time (HH:MM): ";
	cin >> a.EndTime;

	a.PatientID = "";   // لسه مفيش مريض حجز
	a.Time = "";        // فاضي لحد ما مريض يحجز

	vApp.push_back(a);


	Write_AppointmentFile(Appointments_File, vApp); // ⬅️ حفظ في الملف
	cout << " Appointment added successfully!\n";

	return vApp;
}*/

vector<Appointment> Add_Doctor_Appointment(vector<Doctor>& vDoctor, vector<Appointment>& vApp)
{
	Appointment a;

	cout << "Enter Doctor ID: ";
	cin >> a.DoctorID;

	while (!search_Doctor(a.DoctorID, vDoctor))
	{
		cout << "Doctor ID NOT Found! Please Try Again.\n";
		cout << "Enter Doctor ID: ";
		cin >> a.DoctorID;
	}

	cout << "Enter Date (YYYY-MM-DD): ";
	cin >> a.Date;

	cout << "Enter Start Time (HH:MM): ";
	cin >> a.StartTime;

	cout << "Enter End Time (HH:MM): ";
	cin >> a.EndTime;

	int numPatients;
	cout << "Enter Number of Patients (slots): ";
	cin >> numPatients;

	
	// تحويل الأوقات إلى دقائق
	//ex : 16:30 = 16*60  + 30 = 990 min
	int startMin = stoi(a.StartTime.substr(0, 2)) * 60 + stoi(a.StartTime.substr(3, 2));
	int endMin = stoi(a.EndTime.substr(0, 2)) * 60 + stoi(a.EndTime.substr(3, 2));

	//طول كل ميعاد = الفرق ÷ عدد المرضى
	int slotLen = (endMin - startMin) / numPatients;

	// نعمل لوب نولّد مواعيد
	for (int i = 0; i < numPatients; i++)
	{
		Appointment slot; // هتشيل بيانات الميعاد

		// AppID بسيط (App + رقم)
		slot.AppointmentID = "App." + to_string(vApp.size() + 1); //عدد المواعيد اللي موجودة في القائمة+1

		slot.DoctorID = a.DoctorID; //الدكتور والتاريخ نفسهم اللي دخلهم الأدمن مش هيتغيرو
		slot.Date = a.Date;

		int s = startMin + i * slotLen;  //s = وقت بداية المعاد للمريض الحالي
		int e = s + slotLen;

		// تحويل الدقايق لـ HH:MM
		slot.StartTime = (s / 60 < 10 ? "0" : "") + to_string(s / 60) + ":" +
			(s % 60 < 10 ? "0" : "") + to_string(s % 60);

		slot.EndTime = (e / 60 < 10 ? "0" : "") + to_string(e / 60) + ":" +
			(e % 60 < 10 ? "0" : "") + to_string(e % 60);

		slot.Time = ""; //لسه مفيش مريض حجز
		slot.Status = "Available";
		slot.PatientID = "";

		vApp.push_back(slot); //كل لفة من اللوب يضيف معاد جديد
	}

	Write_AppointmentFile(Appointments_File, vApp);
	cout << "Appointments slots added successfully!\n";

	return vApp;
}



vector<Appointment> Patient_Book(string patientID, vector<Appointment>& vApp)
{ //دي فنكشن مسؤولة إنها تخلي المريض يحجز معاد
	string doctorID;
	cout << "Enter Doctor ID: ";
	cin >> doctorID;   


	vector<string> availableDates;  //هتخزن كل التواريخ اللي الدكتور عنده مواعيد فيها
	bool hasAppointments =true; //علشان نعرف هل الدكتور ليه مواعيد أصلاً ولا لأ  

	for (Appointment& a : vApp)
	{
		//هيدور جوا ليسته المواعيد على (أي دي) الدكاتره الي ليهم مواعيد == الأي دي بتاعنا
		if (a.DoctorID == doctorID) 
		{
			if (hasAppointments )   // أول مرة يلاقي معاد
			{   // عرض مواعيد الدكتور
			cout << "\n Available appointments for Doctor (" << doctorID << "):\n";

			cout << left << setw(12) << "Date" << "|"
				 << setw(8) << "From" << "|"
				 << setw(8) << "To" << endl;
			cout << string(30, '-') << endl;
			}

			cout << left << setw(12) << a.Date << "|"
			   	 << setw(8) << a.StartTime << "|"
			     << setw(8) << a.EndTime << endl;

		availableDates.push_back(a.Date); //يخزن تواريخ مواعيد الدكتور في الفكتور عشان المريض يختار منه بعدين
		hasAppointments = false;   //عشان ميطبعش العواميد تاني 
		}
	}
	if (hasAppointments) 
	{
		cout << "No available appointments for this doctor!\n";
		return vApp;
	}

	
	// المريض يختار التاريخ
	string date;  
	bool validDate = false;
		do
		{
			cout << "\n Enter Date (YYYY-MM-DD): ";
			cin >> date;   //هيخزن التاريخ اللي المريض هيكتبه

			for (string& d : availableDates)  //بيمشي على ليسته التواريخ
			{
				if (d == date)  // لو التاريخ اللي المريض كتبه موجود
				{
					validDate = true;
					break;
				}
			}

			if (!validDate)
				cout << "Invalid date! Please choose from the listed dates.\n";

		} while (!validDate);



	// (المريض يختار الوقت (الساعه
	for (Appointment& a : vApp)
	{
		if (a.DoctorID == doctorID && a.Date == date) //احنا كده جوا التاريخ الي المريض اختاره
		{
			cout << "Doctor available from " << a.StartTime	<< " to " << a.EndTime << endl;

			string time;
			do
			{
				cout << "Enter your preferred Time (HH:MM): ";
				cin >> time;

				if (time >= a.StartTime && time <= a.EndTime)
				{
					//  إنشاء نسخة جديدة 
					Appointment newApp = a;
					newApp.PatientID = patientID; //بيتخزن فيه أي دي المريض اللي عمل الحجز.
					newApp.Time = time;  //الساعة اللي المريض اختارها

					// توليد (أي دي) للموعد تلقائي جديد 
					newApp.AppointmentID = "App." + to_string(vApp.size() + 1);



					// نضيفها للـ vector
					vApp.push_back(newApp);


					Write_AppointmentFile(Appointments_File, vApp);
					cout << "Appointment booked successfully at " << time << " on " << a.Date << endl;
					
					return vApp;
				}
				else
				{
				cout << "Time must be between " << a.StartTime << " and " << a.EndTime << endl;
				}
			} while (true);
		}
	}
	//cout << "\nPress Enter to continue...";
	//cin.ignore();
	//cin.get();

	return vApp;
}

void Show_DoctorAppointments(vector<Appointment>&vApp,vector<Patient>&vPatient,vector<Doctor>&vDoctor
	,string doctorID)
{
	//🔹 عرض مواعيد دكتور واحد
	
	    cout << left
		<< setw(15) << "AppID" << "|"
		<< setw(15) << "Date" << "|"
		<< setw(10) << "From" << "|"
		<< setw(10) << "To" << "|"
		<< setw(10) << "Booked" << "|"
		<< setw(20) << "Patient Name"
		<< endl;

	cout << string(80, '-') << endl;

	bool found = false; // علشان نعرف لو لقينا مواعيد ولا لا

	// نلف على كل المواعيد
	for (Appointment& a : vApp)
	{
	//	if (a.MarkForDelete) continue;      // نتخطى المواعيد اللي متشالة
		if (a.DoctorID != doctorID) continue; // نتخطى المواعيد اللي مش بتاعة الدكتور المطلوب
		found = true;

		// نجيب اسم المريض لو فيه حجز
		string patientName = "-";
		if (a.PatientID != "")
		{
			for (Patient& p : vPatient)
			{
				if (p.PatientID == a.PatientID)
				{
					patientName = p.Name;
					break;
				}
			}
		}

		// نعرض بيانات الموعد
		    cout << left
			<< setw(15) << a.AppointmentID << "|"
			<< setw(15) << a.Date << "|"
			<< setw(10) << a.StartTime << "|"
			<< setw(10) << a.EndTime << "|"
			<< setw(10) << (a.PatientID == "" ? "No" : "Yes") << "|"
			<< setw(20) << patientName
			<< endl;
	}

	// لو مفيش مواعيد
	if (!found)
		cout << "No appointments found for this doctor!\n";
}

void Show_AllAppointments(vector<Appointment>& vApp,vector<Patient>& vPatient,vector<Doctor>& vDoctor)
{
	cout << left
		<< setw(15) << "AppID" << "|"
		<< setw(15) << "Doctor" << "|"
		<< setw(15) << "Date" << "|"
		<< setw(10) << "From" << "|"
		<< setw(10) << "To" << "|"
		<< setw(10) << "Booked" << "|"
		<< setw(20) << "Patient Name"
		<< endl;

	cout << string(100, '-') << endl;


	bool found = false; // علشان نعرف لو لقينا مواعيد ولا لا

	// نلف على كل المواعيد
	for (Appointment& a : vApp)
	{
		if (a.MarkForDelete) continue; // نتخطى المواعيد اللي متشالة
		found = true;

		// نجيب اسم الدكتور
		string doctorName = "-";
		for (Doctor& d : vDoctor)
		{
			if (d.DoctorID == a.DoctorID && !d.MarkForDelete)
			{
				doctorName = d.Name;
				break;
			}
		}

		// نجيب اسم المريض لو فيه حجز
		string patientName = "-";
		if (a.PatientID != "")
		{
			for (Patient& p : vPatient)
			{
				if (p.PatientID == a.PatientID && !p.MarkForDelete)
				{
					patientName = p.Name;
					break;
				}
			}
		}

		// نعرض بيانات الموعد
		cout << left
			<< setw(15) << a.AppointmentID << "|"
			<< setw(15) << doctorName << "|"
			<< setw(15) << a.Date << "|"
			<< setw(10) << a.StartTime << "|"
			<< setw(10) << a.EndTime << "|"
			<< setw(10) << (a.PatientID == "" ? "No" : "Yes") << "|"
			<< setw(20) << patientName
			<< endl;
	}

	// لو مفيش مواعيد
	if (!found)
		cout << "No appointments found!\n";
}
	

//--------------------------  Menu ----------------------------------------------------------------

void GoBackToMainMenu()
{
	//خلي البرنامج يوقف شوية لحد ما تدوس أنتر فالنتايج ما تختفيش وتلحق تقراها.
cout << "\nPress Enter to continue...";
cin.ignore();
cin.get();
}
void ShowBanner(const string& title) 
// Banner عام
{
	system("cls");
	cout << "\n\n";
	cout << "   =====================================================\n";
	cout << "   ||                                                  ||\n";
	cout << "   ||  *****   " << title   << "   *****             ||\n";
	cout << "   ||                                                  ||\n";
	cout << "   =====================================================\n";
}



//- Patient Menu -//
void Patient_Menu(vector<Patient>& vPatient, vector<Doctor>& vDoctor, vector<Appointment>& vApp)
{
	string patientID;
	cout << "\nEnter your Patient ID: ";
	cin >> patientID;

	bool found = false;

	for (Patient& p : vPatient)
	{
		if (p.PatientID == patientID && !p.MarkForDelete)
		{
			found = true;
			int choice;

			do
			{
				system("cls");
				ShowBanner("PATIENT PORTAL");

				cout << "\n";
				cout << "                  ==================================\n";
				cout << "                  |         PATIENT MENU            |\n";
				cout << "                  ==================================\n";
				cout << "                  | 1. View My Info                 |\n";
				cout << "                  | 2. View My Doctor Info          |\n";
				cout << "                  | 3. Book Appointment             |\n"; // 👈 جديد
				cout << "                  | 0. Back to Main Menu            |\n";
				cout << "                  ==================================\n";

				cout << "Enter choice: ";
				cin >> choice;

				switch (choice)
				{
				case 1:
					system("cls");
					Print_Patient_card(p);
					GoBackToMainMenu();
					break;

				case 2:
					for (Doctor& d : vDoctor)
					{
						if (d.DoctorID == p.DoctorID && !d.MarkForDelete)
						{
							system("cls");
							Print_Doctor_card(d);
							GoBackToMainMenu();
						}
					}
					break;

				case 3:
					system("cls");
					Patient_Book(patientID, vApp);
					GoBackToMainMenu();
					break;

				case 0:
					cout << "Returning to Main Menu...\n";
					break;

				default:
					cout << "Invalid choice, try again!\n";
				}
			} while (choice != 0);

			break;
		}
	}

	if (!found) {
		cout << "Patient with ID (" << patientID << ") not found!\n";
	}
}


//- Doctor Menu -//
void Doctor_Menu(vector<Patient>& vPatient, vector<Doctor>& vDoctor, vector<Appointment>& vApp)
{
	string doctorID;
	cout << "\nEnter your Doctor ID: ";
	cin >> doctorID;

	bool found = false;

	for (Doctor& d : vDoctor)
	{
		if (d.DoctorID == doctorID && !d.MarkForDelete)
		{
			found = true;
			int choice;

			do
			{
				system("cls");

				ShowBanner("DOCTOR  PORTAL");

				cout << "\n";
				cout << "                  ==================================\n";
				cout << "                  |          DOCTOR MENU            |\n";
				cout << "                  ==================================\n";
				cout << "                  | 1. View My Info                 |\n";
				cout << "                  | 2. View My Patients             |\n";
				cout << "                  | 3. View My Appointments         |\n"; //  جديد
				cout << "                  | 0. Back to Main Menu            |\n";
				cout << "                  ==================================\n";

				cout << "Enter choice: ";
				cin >> choice;

				switch (choice)
				{
				case 1:
					system("cls");
					Print_Doctor_card(d);
					GoBackToMainMenu();
					
					break;

				case 2:
				{
					system("cls");
					cout << "\n--- Patients of Doctor: " << d.Name << " ---\n";
					bool PatientFound = false;

					for (Patient& p : vPatient)
					{
						if (p.DoctorID == doctorID && !p.MarkForDelete)
						{
							Print_Patient_card(p);
							PatientFound = true;
						}
					}
					if (!PatientFound)
						cout << "No patients found for Doctor (" << d.Name << ").\n";

					GoBackToMainMenu();
					break;
				}

				case 3: // عرض المواعيد
					system("cls");
					Show_DoctorAppointments(vApp, vPatient, vDoctor, doctorID);

					GoBackToMainMenu();
					
					break;

				case 0:
					cout << "Returning to Main Menu...\n";
					break;

				default:
					cout << "Invalid choice, try again!\n";
				}
			} while (choice != 0);

			break;
		}
	}

	if (!found)
	{
		cout << "Doctor with ID (" << doctorID << ") not found!\n";
	}
}


// - Admin Menu -//
void Manage_Patients_Menu(vector<Patient>& vPatient, vector<Doctor>& vDoctor)
{
	int choice;

	do {
		system("cls");

		ShowBanner("PATIENT  DASHBOARD");

		cout << "\n";
		cout << "                  ==================================\n";
		cout << "                  |          PATIENT MENU            |\n";
		cout << "                  ==================================\n";
		cout << "                  | 1. Add Patient                   |\n";
		cout << "                  | 2. Update Patient                |\n";
		cout << "                  | 3. Delete Patient                |\n";
		cout << "                  | 4. Find Patient by ID            |\n";
		cout << "                  | 5. Show All Patients             |\n";
		cout << "                  | 0. Back to Admin Menu            |\n";
		cout << "                  ==================================\n";

		cout << "Enter choice: ";
		cin >> choice;

		switch (choice)
		{
		case 1:
			system("cls");
			Add_Patient(vPatient, vDoctor);
			GoBackToMainMenu();

			break;

		case 2:
			system("cls");
			Update_Patient(vPatient, vDoctor);
			GoBackToMainMenu();

			break;

		case 3:
			system("cls");
			Delete_Patient(vPatient);
			GoBackToMainMenu();

			break;

		case 4:
			system("cls");
			Find_PatientByID(vPatient);
			GoBackToMainMenu();

			break;

		case 5:
			system("cls");
			Show_AllPatients(vPatient);
			GoBackToMainMenu();

			break;

		case 0:
			cout << "Returning to Admin Menu...\n";
			break;

		default:
			cout << "Invalid choice, try again!\n";
		}

	} while (choice != 0);
}
void Manage_Doctors_Menu(vector<Patient>& vPatient, vector<Doctor>& vDoctor)
{
	int choice;

	do {
		system("cls");

		ShowBanner("Patient  DASHBOARD");

		cout << "\n";
		cout << "                  ==================================\n";
		cout << "                  |          DOCTOR MENU            |\n";
		cout << "                  ==================================\n";
		cout << "                  | 1. Add Doctor                   |\n";
		cout << "                  | 2. Update Doctor                |\n";
		cout << "                  | 3. Delete Doctor                |\n";
		cout << "                  | 4. Find Doctor by ID            |\n";
		cout << "                  | 5. Show All Doctors             |\n";
		cout << "                  | 0. Back to Admin Menu           |\n";
		cout << "                  ==================================\n";

		cout << "Enter choice: ";
		cin >> choice;

		switch (choice)
		{

		case 1:
			system("cls");
			Add_Doctor(vDoctor);
			GoBackToMainMenu();


			break;

		case 2:
			system("cls");
			Update_Doctor(vDoctor);
			GoBackToMainMenu();

			break;

		case 3:
			system("cls");
			Delete_Doctor(vDoctor);
			GoBackToMainMenu();

			break;

		case 4:
			system("cls");
			Find_DoctorByID(vDoctor);
			GoBackToMainMenu();

			break;


		case 5:
			system("cls");
			Show_AllDoctors(vDoctor);
			GoBackToMainMenu();
			break;


		case 0:
			cout << "Returning to Admin Menu...\n";
			break;

		default:
			cout << "Invalid choice, try again!\n";
		}

	} while (choice != 0);
}
void Manage_Appointments_Menu(vector<Patient>& vPatient, vector<Doctor>& vDoctor, vector<Appointment>& vApp)
{
	int choice;

	do {
		system("cls");
		ShowBanner("APPOINTMENT DASHBOARD");

		cout << "\n";
		cout << "                  ==================================\n";
		cout << "                  |       APPOINTMENT MENU          |\n";
		cout << "                  ==================================\n";
		cout << "                  | 1. Add Doctor Appointment       |\n";
		cout << "                  | 2. Show All Appointments        |\n";
		cout << "                  | 0. Back to Admin Menu           |\n";
		cout << "                  ==================================\n";

		cout << "Enter choice: ";
		cin >> choice;

		switch (choice)
		{
		case 1:
			system("cls");
			Add_Doctor_Appointment(vDoctor, vApp);
			GoBackToMainMenu();
			break;

		case 2:
			system("cls");
			Show_AllAppointments(vApp, vPatient, vDoctor);
			GoBackToMainMenu();
			break;

		case 0:
			cout << "Returning to Admin Menu...\n";
			break;

		default:
			cout << "Invalid choice, try again!\n";
		}

	} while (choice != 0);
}


void Admin_Menu(vector<Patient>& vPatient, vector<Doctor>& vDoctor, vector<Appointment>& vApp)
{
	int choice;
	do {
		system("cls");
		ShowBanner("ADMIN CONTROL PANEL");

		cout << "\n";
		cout << "                  ==================================\n";
		cout << "                  |          ADMIN  MENU            |\n";
		cout << "                  ==================================\n";
		cout << "                  | 1. Manage Patients              |\n";
		cout << "                  | 2. Manage Doctors               |\n";
		cout << "                  | 3. Manage Appointments          |\n"; // 👈 جديد
		cout << "                  | 0. Back to Main Menu            |\n";
		cout << "                  ==================================\n";

		cout << "Enter choice: ";
		cin >> choice;

		switch (choice)
		{
		case 1:
			system("cls");
			Manage_Patients_Menu(vPatient, vDoctor);
			break;

		case 2:
			system("cls");
			Manage_Doctors_Menu(vPatient,vDoctor);
			break;

		case 3: // 👈 جديد
			system("cls");
			Manage_Appointments_Menu(vPatient, vDoctor, vApp);
			break;

		case 0:
			cout << "Returning to Main Menu...\n";
			break;

		default:
			cout << "Invalid choice, please try again!\n";
		}

	} while (choice != 0);
}


void MainMenu(vector<Patient>& vPatient, vector<Doctor>& vDoctor, vector<Appointment>& vApp)
{
	int choice;
	do {
		system("cls");
		ShowBanner("HOSPITAL MANAGEMENT");

		cout << "\n";
		cout << "              ==================================\n";
		cout << "              |           MAIN MENU            |\n";
		cout << "              ==================================\n";
		cout << "              | 1. Admin Panel                 |\n";
		cout << "              | 2. Doctor Portal               |\n";
		cout << "              | 3. Patient Portal              |\n";
		cout << "              | 0. Exit                        |\n";
		cout << "              ==================================\n";

		cout << "Enter choice: ";
		cin >> choice;

		switch (choice)
		{
		case 1:
			system("cls");
			Admin_Menu(vPatient, vDoctor, vApp); // ⬅️ نمرر vApp
			break;

		case 2:
			system("cls");
			Doctor_Menu(vPatient, vDoctor,vApp);
			break;

		case 3:
			system("cls");
			Patient_Menu(vPatient, vDoctor, vApp); // ⬅️ نمرر vApp
			break;

		case 0:
			cout << "Exiting program...\n";
			break;

		default:
			cout << "Invalid choice, please try again.\n";
		}

	} while (choice != 0);
}

int main()
{
	vector<Patient> vPatient;
	vector<Doctor> vDoctor;
	vector<Appointment> vApp;

	// تحميل البيانات من الملفات
	Read_PatientFile(Patients_File, vPatient);
	Read_DoctorFile(Doctors_File, vDoctor);
	Read_AppointmentFile(Appointments_File, vApp);

	MainMenu(vPatient, vDoctor, vApp);
}


