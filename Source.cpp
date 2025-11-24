#include <iostream>
using namespace std;

//Музичний калейдоскоп

struct Disc {
	char* name = nullptr;
	size_t nameSize = 0;
	int releaseYear = 0;
	char* format = nullptr;
	size_t formatSize = 0;
	int numOfSongs = 0;
	int duration = 0;
	char* artist = nullptr;
	size_t artistSize = 0;
};

struct Kaleidoscope
{
	Disc* discArray = nullptr;
	size_t discArraySize = 0;
	size_t position = 0;
};

void FillDisc(Disc& disc, const char* name, int releaseYear, const char* format, int numOfSongs, int duration, const char* artist);
void DeleteDynamicMemoryDisc(Disc& disc);
void PrintDisc(Disc& disc);

void AddDiscToKaleidoscope(Kaleidoscope& kaleidoscope, Disc& disc);
void AddDiscToKaleidoscope(Kaleidoscope& kaleidoscope, const  char* name, int releaseYear, const  char* format, int numOfSongs, int duration, const char* artist);
void DeleteDynamicMemoryKaleidoscope(Kaleidoscope& kaleidoscope);
void PrintKaleidoscope(Kaleidoscope& kaleidoscope);

void PrintByArtist(Kaleidoscope& kaleidoscope, const char* artist);

void ChangeName(Kaleidoscope& kaleidoscope, const char* name);
void ChangeReleaseYear(Kaleidoscope& kaleidoscope, int releaseYear);
void ChangeFormat(Kaleidoscope& kaleidoscope, const char* format);
void ChangeNumOfSongs(Kaleidoscope& kaleidoscope, int numOfSongs);
void ChangeDuration(Kaleidoscope& kaleidoscope, int duration);
void ChangeArtist(Kaleidoscope& kaleidoscope, const char* artist);

void ChangeName(Disc& disc, const char* name);
void ChangeReleaseYear(Disc& disc, int releaseYear);
void ChangeFormat(Disc& disc, const char* format);
void ChangeNumOfSongs(Disc& disc, int numOfSongs);
void ChangeDuration(Disc& disc, int duration);
void ChangeArtist(Disc& disc, const char* artist);
void SortByDuration(Kaleidoscope& kaleidoscope);

void PrintByYear(Kaleidoscope& kaleidoscope, int releaseYear);
int FindDiscByDuration(Kaleidoscope& kaleidoscope, const char* format);

void PrintTable(Kaleidoscope& kaleidoscope);

int main()
{

}

void FillDisc(Disc& disc, const char* name, int releaseYear, const char* format, int numOfSongs, int duration, const char* artist)
{
	if (name != nullptr && format != nullptr && artist != nullptr)
	{
		DeleteDynamicMemoryDisc(disc);

		disc.nameSize = strlen(name);
		disc.name = new char[disc.nameSize + 1];
		strcpy_s(disc.name, disc.nameSize + 1, name);

		disc.releaseYear = releaseYear;

		disc.formatSize = strlen(format);
		disc.format = new char[disc.formatSize + 1];
		strcpy_s(disc.format, disc.formatSize + 1, format);

		disc.numOfSongs = numOfSongs;

		disc.duration = duration;

		disc.artistSize = strlen(artist);
		disc.artist = new char[disc.artistSize + 1];
		strcpy_s(disc.artist, disc.artistSize + 1, artist);
	}

	else
	{
		cout << "Fill error\n";
	}
}

void DeleteDynamicMemoryDisc(Disc& disc)
{
	if (disc.name != nullptr)
	{
		delete[] disc.name;
		disc.name = nullptr;
		disc.nameSize = 0;
	}
	if (disc.format != nullptr)
	{
		delete[] disc.format;
		disc.format = nullptr;
		disc.formatSize = 0;
	}
	if (disc.artist != nullptr)
	{
		delete[] disc.artist;
		disc.artist = nullptr;
		disc.artistSize = 0;
	}
}

void PrintDisc(Disc& disc)
{
	cout << "\n..............................\n";
	cout << "Name: " << disc.name << endl;
	cout << "Release year: " << disc.releaseYear << endl;
	cout << "Format: " << disc.format << endl;
	cout << "Amount of songs: " << disc.numOfSongs << endl;
	cout << "Duration: " << disc.duration << endl;
	cout << "Artist: " << disc.artist << endl;
}

void AddDiscToKaleidoscope(Kaleidoscope& kaleidoscope, Disc& disc)
{
	if (kaleidoscope.discArray == nullptr)
	{
		kaleidoscope.discArraySize = 4;
		kaleidoscope.position = 0;
		kaleidoscope.discArray = new Disc[kaleidoscope.discArraySize];
	}
	else if (kaleidoscope.position == kaleidoscope.discArraySize - 1)
	{
		Disc* tempArray = new Disc[kaleidoscope.discArraySize * 2];
		for (size_t i = 0; i < kaleidoscope.discArraySize; i++)
		{
			tempArray[i] = kaleidoscope.discArray[i];
		}

		delete[] kaleidoscope.discArray;
		kaleidoscope.discArray = tempArray;
		kaleidoscope.discArraySize *= 2;
	}
	kaleidoscope.discArray[kaleidoscope.position++] = disc;
}

void AddDiscToKaleidoscope(Kaleidoscope& kaleidoscope, const char* name, int releaseYear, const char* format, int numOfSongs, int duration, const char* artist)
{
	Disc temp;
	FillDisc(temp, name, releaseYear, format, numOfSongs, duration, artist);
	AddDiscToKaleidoscope(kaleidoscope, temp);
}

void DeleteDynamicMemoryKaleidoscope(Kaleidoscope& kaleidoscope)
{
	if (kaleidoscope.discArray != nullptr)
	{
		for (size_t i = 0; i < kaleidoscope.position; i++)
		{
			DeleteDynamicMemoryDisc(kaleidoscope.discArray[i]);
		}
		delete[] kaleidoscope.discArray;
		kaleidoscope.discArray = nullptr;
		kaleidoscope.discArraySize = 0;
		kaleidoscope.position = 0;
	}
}

void PrintKaleidoscope(Kaleidoscope& kaleidoscope)
{
	if (kaleidoscope.discArray != nullptr)
	{
		for (size_t i = 0; i < kaleidoscope.position; i++)
		{
			PrintDisc(kaleidoscope.discArray[i]);
		}
	}
}

void PrintByArtist(Kaleidoscope& kaleidoscope, const char* artist)
{
	if (artist != nullptr)
	{
		if (kaleidoscope.discArray != nullptr)
		{
			for (size_t i = 0; i < kaleidoscope.position; i++)
			{
				if (strcmp(kaleidoscope.discArray[i].artist, artist) == 0)
				{
					PrintDisc(kaleidoscope.discArray[i]);
				}
			}
		}
	}
}

void ChangeName(Kaleidoscope& kaleidoscope, const char* name)
{
	if (name != nullptr)
	{
		for (size_t i = 0; i < kaleidoscope.position; i++)
		{
			delete[] kaleidoscope.discArray[i].name;

			kaleidoscope.discArray[i].nameSize = strlen(name);
			kaleidoscope.discArray[i].name = new char[kaleidoscope.discArray[i].nameSize + 1];
			strcpy_s(kaleidoscope.discArray[i].name, kaleidoscope.discArray[i].nameSize + 1, name);
		}

	}
}

void ChangeReleaseYear(Kaleidoscope& kaleidoscope, int releaseYear)
{
	for (size_t i = 0; i < kaleidoscope.position; i++)
	{
		kaleidoscope.discArray[i].releaseYear = releaseYear;
	}
}

void ChangeFormat(Kaleidoscope& kaleidoscope, const char* format)
{
	for (size_t i = 0; i < kaleidoscope.position; i++)
	{
		delete[] kaleidoscope.discArray[i].format;

		kaleidoscope.discArray[i].formatSize = strlen(format);
		kaleidoscope.discArray[i].format = new char[kaleidoscope.discArray[i].formatSize + 1];
		strcpy_s(kaleidoscope.discArray[i].format, kaleidoscope.discArray[i].formatSize + 1, format);
	}
}

void ChangeNumOfSongs(Kaleidoscope& kaleidoscope, int numOfSongs)
{
	for (size_t i = 0; i < kaleidoscope.position; i++)
	{
		kaleidoscope.discArray[i].numOfSongs = numOfSongs;
	}
}

void ChangeDuration(Kaleidoscope& kaleidoscope, int duration)
{
	for (size_t i = 0; i < kaleidoscope.position; i++)
	{
		kaleidoscope.discArray[i].duration = duration;
	}
}

void ChangeArtist(Kaleidoscope& kaleidoscope, const char* artist)
{
	if (artist != nullptr)
	{
		for (size_t i = 0; i < kaleidoscope.position; i++)
		{
			delete[] kaleidoscope.discArray[i].artist;

			kaleidoscope.discArray[i].artistSize = strlen(artist);
			kaleidoscope.discArray[i].artist = new char[kaleidoscope.discArray[i].artistSize + 1];
			strcpy_s(kaleidoscope.discArray[i].artist, kaleidoscope.discArray[i].artistSize + 1, artist);
		}

	}
}

void ChangeName(Disc& disc, const char* name)
{
	if (name != nullptr)
	{
		delete[] disc.name;

		disc.nameSize = strlen(name);
		disc.name = new char[disc.nameSize + 1];
		strcpy_s(disc.name, disc.nameSize + 1, name);
	}
}

void ChangeReleaseYear(Disc& disc, int releaseYear)
{
	disc.releaseYear = releaseYear;
}

void ChangeFormat(Disc& disc, const char* format)
{
	if (format != nullptr)
	{
		delete[] disc.format;

		disc.formatSize = strlen(format);
		disc.format = new char[disc.formatSize + 1];
		strcpy_s(disc.format, disc.formatSize + 1, format);
	}
}

void ChangeNumOfSongs(Disc& disc, int numOfSongs)
{
	disc.numOfSongs = numOfSongs;
}

void ChangeDuration(Disc& disc, int duration)
{
	disc.duration = duration;
}

void ChangeArtist(Disc& disc, const char* artist)
{
	if (artist != nullptr)
	{
		delete[] disc.artist;

		disc.artistSize = strlen(artist);
		disc.artist = new char[disc.artistSize + 1];
		strcpy_s(disc.artist, disc.artistSize + 1, artist);
	}
}

void SortByDuration(Kaleidoscope& kaleidoscope)
{
	if (kaleidoscope.discArray != nullptr && kaleidoscope.position > 1)
	{
		for (size_t i = 0; i < kaleidoscope.position - 1; i++)
		{
			for (size_t j = 0; j < kaleidoscope.position - 1 - i; j++)
			{
				if (kaleidoscope.discArray[j].duration > kaleidoscope.discArray[j + 1].duration)
				{
					Disc temp = kaleidoscope.discArray[j];
					kaleidoscope.discArray[j] = kaleidoscope.discArray[j + 1];
					kaleidoscope.discArray[j + 1] = temp;
				}
			}
		}
	}
}

void PrintByYear(Kaleidoscope& kaleidoscope, int releaseYear)
{
	if (kaleidoscope.discArray != nullptr)
	{
		for (size_t i = 0; i < kaleidoscope.position; i++)
		{
			if (kaleidoscope.discArray[i].releaseYear > releaseYear)
			{
				PrintDisc(kaleidoscope.discArray[i]);
			}
		}
	}
}

int FindDiscByDuration(Kaleidoscope& kaleidoscope, const char* format)
{
	int maxDuration = 0;
	int index;

	if (format != nullptr)
	{
		if (kaleidoscope.discArray != nullptr)
		{
			for (size_t i = 0; i < kaleidoscope.position; i++)
			{
				if (strcmp(kaleidoscope.discArray[i].format, format) == 0)
				{
					if (kaleidoscope.discArray[i].duration > maxDuration)
					{
						kaleidoscope.discArray[i].duration = maxDuration;
						index = i;
					}
				}
			}
			return index;
		}
	}
	return -1;
}

void PrintTable(Kaleidoscope& kaleidoscope)
{
	if (kaleidoscope.discArray != nullptr)
	{
		cout << "Name\tRelease year\tFormat\tAmount of songs\tDuration\tArtist";

		for (size_t i = 0; i < kaleidoscope.position; i++)
		{
			cout << endl << kaleidoscope.discArray[i].name << "\t";
			cout << "\t" << kaleidoscope.discArray[i].releaseYear;
			cout << "\t" << kaleidoscope.discArray[i].format << "\t";
			cout << "\t" << kaleidoscope.discArray[i].numOfSongs;
			cout << "\t" << kaleidoscope.discArray[i].duration << "\t";
			cout << "\t" << kaleidoscope.discArray[i].artist;
		}
	}
}
