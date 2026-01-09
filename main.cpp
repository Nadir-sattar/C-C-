#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>


using namespace std;

enum class SensorType
{
	Altitude,
	SpeedInKmh,
	FuelConsumption
};

class SensorData
{
	float value;
	SensorType sensorType;
	time_t time;
public:
	SensorType GetSensorType() { return sensorType; }
	float GetValue() { return value; }
	void SetValue(float v) { value = v; }
	time_t GetTime() { return time; }
	SensorData(SensorType sensorType, float value, time_t time)
	{
		this->value = value;
		this->sensorType = sensorType;
		this->time = time;
	}
};


void FillData(vector<SensorData> &v);
time_t CreateTime(int year, int month, int day, int hour, int minute, int second);
int main()
{
	vector<SensorData> sensorData;
	FillData(sensorData);

		// DEL 1
	time_t start = CreateTime(2012, 1, 2, 0, 0, 0);
	time_t end   = CreateTime(2012, 1, 3, 0, 0, 0);

	int count = (int)count_if(sensorData.begin(), sensorData.end(),
		[start, end](SensorData& s)
		{
			return s.GetSensorType() == SensorType::Altitude &&
				   s.GetTime() >= start &&
				   s.GetTime() < end;
		});

	cout << "Antal Altitude-registreringar den 2012-01-02: " << count << endl;

		// DEL 2
	bool found = any_of(sensorData.begin(), sensorData.end(),
		[](SensorData& s)
		{
			return s.GetSensorType() == SensorType::SpeedInKmh &&
				   s.GetValue() > 99.9f;
		});

	if (found)
		cout << "Maxhastighet uppnådd" << endl;
	else
		cout << "Ingen maxhastighet uppnådd" << endl;

		// Del 3
		for_each(sensorData.begin(), sensorData.end(),
		[](SensorData& s)
		{
			if (s.GetSensorType() == SensorType::FuelConsumption)
				s.SetValue(s.GetValue() * 1.75f); // öka med 75%
		});

	cout << "FuelConsumption har uppdaterats (+75%)." << endl;
}

void FillData(vector<SensorData>& v)
{
	srand(time(NULL));

	time_t tid = CreateTime(2012, 1, 1, 1, 1, 1 );
	for (int i = 0; i < 100000; i++)
	{
		SensorType type = static_cast<SensorType>(rand() % 3);
		float value = 0.0f;
		if (type == SensorType::Altitude)
			value = rand() % 1000;
		else if (type == SensorType::FuelConsumption)
			value = rand() * 3.0f;
		else if (type == SensorType::SpeedInKmh)
			value = rand() % 110;
		else
		{
			value = 99;
		}
		v.push_back(SensorData(type,value,tid));
		tid = tid + rand() % 10 + 1;
	}
}

time_t CreateTime(int year, int month, int day, int hour, int minute, int second)
{
	struct tm tid = { 0 };
	tid.tm_year = year-1900;
	tid.tm_mon = month - 1;
	tid.tm_mday = day;
	tid.tm_hour = hour;
	tid.tm_min = minute;
	tid.tm_sec = second;
	return mktime(&tid);
}
