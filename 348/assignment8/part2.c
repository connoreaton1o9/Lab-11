
#include <stdio.h>


double convert(double temp, char initial, char convert_to);

int main(void) {
	double temp = 0;
	char i;
	char c;
	char *a;
	char *cat;

	printf("Enter a temperature: ");
	scanf("%lf", &temp);
	printf("What unit is it in?(f/c/k) ");
	scanf(" %c", &i);
	printf("What do you wat to convert it to?(f/c/k) ");
	scanf(" %c", &c);
	double Converted = convert(temp, i, c);
	double Absolute = convert(temp, i, 'c');
	if (Absolute < 0){
		cat = "Freezing";
		a = "It is Freezing";
	}
	else if (Absolute < 10){
		cat = "Cold";
		a = "It is very cold";
	}
	else if (Absolute < 25){
		cat = "Comfortable";
		a = "It is nice outside";
	}
	else if (Absolute < 35){
		cat = "Hot";
		a = "It is hot outside";
	}
	else {
		cat = "Extreme Heat";
		a = "Its is very hot!";
	}
	printf("Temperature category: %s", cat);
	printf("Converted temperature: %.2f %c", Converted, c);
	printf("Weather advisory: %s", a);
}

double convert(double temp, char initial, char convert) {
	if (initial == 'f' && convert == 'c'){
	       return (5.0/9.0)*(temp - 32);
	}
	else if (initial == 'f' && convert == 'k'){
		return (5.0/9.0) * (temp - 32) + 273.15;
	}
	else if (initial == 'c' && convert == 'f'){
		return (9.0/5.0) * temp + 32;
	}
	else if (initial == 'c' && convert == 'k'){
		return temp + 273.15;
	}
	else if (initial == 'k' && convert == 'f'){
		return (9.0/5.0)*(temp - 273.15) + 32;
	}
	else if (initial == 'k' && convert == 'c'){
		return temp - 273.15;
	}
	else {
		printf("Invalid Input\n");
		return 0.0;
	}
}
