package com.king.enhanced;

import android.os.Bundle;
import android.os.Environment;
import android.system.ErrnoException;
import android.system.Os;

import java.io.File;

import org.libsdl.app.SDLActivity;

public class MainActivity extends SDLActivity {
    // Каталог данных игры отдаётся до загрузки libmain.so: статические
    // конструкторы игры уже читают truck.ini относительно текущего каталога
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        File dir = getExternalFilesDir(null);
        // Некоторые прошивки отдают путь на отсутствующей карте памяти
        if (dir == null || !dir.isDirectory()) {
            dir = new File(Environment.getExternalStorageDirectory(), "Android/data/" + getPackageName() + "/files");
        }
        if (dir.isDirectory()) {
            try {
                Os.setenv("KING_DATA_DIR", dir.getAbsolutePath(), true);
            } catch (ErrnoException e) {
                // Без каталога данных игра сообщит об отсутствии файлов
            }
        }
        super.onCreate(savedInstanceState);
    }

    // SDL3 вшит статически в libmain.so
    @Override
    protected String[] getLibraries() {
        return new String[] {"main"};
    }
}
