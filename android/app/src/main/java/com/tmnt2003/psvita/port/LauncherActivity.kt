package com.tmnt2003.psvita.port

import android.app.Activity
import android.content.Intent
import android.content.pm.PackageManager
import android.net.Uri
import android.os.Bundle
import android.os.Environment
import android.util.Log
import android.view.View
import android.widget.*
import androidx.core.app.ActivityCompat
import androidx.core.content.ContextCompat
import java.io.File

class LauncherActivity : Activity() {
    private lateinit var textureResSpinner: Spinner
    private lateinit var graphicsSpinner: Spinner
    private lateinit var aspectSpinner: Spinner
    private lateinit var filePickerButton: Button
    private lateinit var launchButton: Button
    private lateinit var statusTextView: TextView

    private val textureResOptions = arrayOf("Low", "Medium", "High", "Original")
    private val graphicsOptions = arrayOf("Performance", "Cel-Shading")
    private val aspectOptions = arrayOf("Widescreen", "4:3")

    private var selectedGameFilesDir: File? = null

    private val PERMISSIONS = arrayOf(
        android.Manifest.permission.READ_EXTERNAL_STORAGE,
        android.Manifest.permission.WRITE_EXTERNAL_STORAGE
    )
    private val REQUEST_PERMISSIONS = 1001

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_launcher)

        textureResSpinner = findViewById(R.id.texture_res_spinner)
        graphicsSpinner = findViewById(R.id.graphics_spinner)
        aspectSpinner = findViewById(R.id.aspect_spinner)
        filePickerButton = findViewById(R.id.file_picker_button)
        launchButton = findViewById(R.id.launch_button)
        statusTextView = findViewById(R.id.status_text_view)

        // Setup Spinners
        textureResSpinner.adapter = ArrayAdapter(this, android.R.layout.simple_spinner_item, textureResOptions)
        graphicsSpinner.adapter = ArrayAdapter(this, android.R.layout.simple_spinner_item, graphicsOptions)
        aspectSpinner.adapter = ArrayAdapter(this, android.R.layout.simple_spinner_item, aspectOptions)

        // File Picker
        filePickerButton.setOnClickListener {
            pickGameFiles()
        }

        // Launch Game
        launchButton.setOnClickListener {
            launchGame()
        }

        // Check permissions
        checkPermissions()
    }

    private fun pickGameFiles() {
        val intent = Intent(Intent.ACTION_OPEN_DOCUMENT_TREE)
        startActivityForResult(intent, 1002)
    }

    override fun onActivityResult(requestCode: Int, resultCode: Int, data: Intent?) {
        super.onActivityResult(requestCode, resultCode, data)
        if (requestCode == 1002 && resultCode == RESULT_OK) {
            data?.data?.let { uri ->
                contentResolver.takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION)
                selectedGameFilesDir = File(uri.path ?: "")
                statusTextView.text = "Files selected: ${selectedGameFilesDir?.name}"
            }
        }
    }

    private fun launchGame() {
        if (selectedGameFilesDir == null) {
            Toast.makeText(this, "Please select game files first", Toast.LENGTH_SHORT).show()
            return
        }

        // Pass settings via Intent extras
        val intent = Intent("com.tmnt2003.psvita.port.LAUNCH_GAME")
        intent.putExtra("TEXTURE_RES", textureResSpinner.selectedItemPosition) // 0=Low, 1=Med, 2=High, 3=Original
        intent.putExtra("GRAPHICS", graphicsSpinner.selectedItemPosition) // 0=Performance, 1=Cel-Shading
        intent.putExtra("ASPECT", aspectSpinner.selectedItemPosition) // 0=Widescreen, 1=4:3
        intent.putExtra("GAME_FILES_DIR", selectedGameFilesDir?.absolutePath)

        startActivity(intent)
    }

    private fun checkPermissions() {
        val missing = PERMISSIONS.filter {
            ContextCompat.checkSelfPermission(this, it) != PackageManager.PERMISSION_GRANTED
        }
        if (missing.isNotEmpty()) {
            ActivityCompat.requestPermissions(this, missing.toTypedArray(), REQUEST_PERMISSIONS)
        }
    }

    override fun onRequestPermissionsResult(requestCode: Int, permissions: Array<out String>, grantResults: IntArray) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults)
        if (requestCode == REQUEST_PERMISSIONS) {
            if (grantResults.all { it == PackageManager.PERMISSION_GRANTED }) {
                statusTextView.text = "Permissions granted"
            } else {
                statusTextView.text = "Permissions required for file access"
            }
        }
    }
}
