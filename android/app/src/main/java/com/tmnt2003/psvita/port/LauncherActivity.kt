package com.tmnt2003.psvita.port

import android.app.Activity
import android.content.Intent
import android.content.pm.PackageManager
import android.net.Uri
import android.os.Bundle
import android.os.Environment
import android.util.Log
<<<<<<< HEAD
import android.view.*
=======
import android.view.View
>>>>>>> origin/arena/bbae8122-tmnt-2003-psvita-port-androidf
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
<<<<<<< HEAD
    private lateinit var controlOverlay: ControlOverlayView

    private val textureResOptions = arrayOf("Low (0.5x)", "Medium (0.75x)", "High (1.0x)", "Original (1.0x)")
    private val graphicsOptions = arrayOf("Performance (Fast)", "Cel-Shading (Quality)")
    private val aspectOptions = arrayOf("Widescreen", "4:3 (Bars)")
=======

    private val textureResOptions = arrayOf("Low", "Medium", "High", "Original")
    private val graphicsOptions = arrayOf("Performance", "Cel-Shading")
    private val aspectOptions = arrayOf("Widescreen", "4:3")
>>>>>>> origin/arena/bbae8122-tmnt-2003-psvita-port-androidf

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
<<<<<<< HEAD
        controlOverlay = findViewById(R.id.control_overlay)
=======
>>>>>>> origin/arena/bbae8122-tmnt-2003-psvita-port-androidf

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
<<<<<<< HEAD

        // Enable editable control overlay
        controlOverlay.setOnControlChangedListener { buttons, axes, pov ->
            // Update native state via JNI (placeholder)
            // NativeActivity.nativeUpdateInput(buttons, axes, pov)
            Log.i("TMNT_Launcher", "Controls updated: buttons=$buttons, axes=$axes, pov=$pov")
            statusTextView.text = "Controls updated. Ready to launch."
        }
=======
>>>>>>> origin/arena/bbae8122-tmnt-2003-psvita-port-androidf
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

<<<<<<< HEAD
        // Optimization flag: Low-end mode if performance is selected
        val isPerformance = graphicsSpinner.selectedItemPosition == 0
        intent.putExtra("OPTIMIZATION_LOW_END", isPerformance)

=======
>>>>>>> origin/arena/bbae8122-tmnt-2003-psvita-port-androidf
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
<<<<<<< HEAD

// Custom View for Editable On-Screen Controls (Turtle Ninja Style)
class ControlOverlayView @JvmOverloads constructor(
    context: Context, attrs: AttributeSet? = null, defStyleAttr: Int = 0
) : View(context, attrs, defStyleAttr) {

    private var buttons = 0
    private val axes = IntArray(4) { 0 }
    private var pov = 0

    private var onControlChangedListener: ((Int, IntArray, Int) -> Unit)? = null

    fun setOnControlChangedListener(listener: (Int, IntArray, Int) -> Unit) {
        this.onControlChangedListener = listener
    }

    // Editable control positions (Turtle Ninja style: Green/Brown/Orange/Purple)
    // Positions are relative (0.0 to 1.0) to allow scaling on any screen
    private val controlPositions = mutableMapOf(
        "WeakAttack" to Pair(0.85f, 0.85f), // Cross/A (Bottom Right)
        "StrongAttack" to Pair(0.85f, 0.65f), // Circle/B (Top Right)
        "Jump" to Pair(0.15f, 0.75f), // Square/X (Left)
        "Shuriken" to Pair(0.15f, 0.55f), // Triangle/Y (Top Left)
        "Dash" to Pair(0.05f, 0.1f), // L Trigger (Top Left Corner)
        "Select" to Pair(0.5f, 0.9f), // Select (Bottom Center)
        "AirJuggling" to Pair(0.95f, 0.1f), // R Trigger (Top Right Corner)
        "Special" to Pair(0.5f, 0.1f) // L+R (Top Center)
    )

    override fun onDraw(canvas: Canvas) {
        super.onDraw(canvas)
        val paint = Paint().apply {
            style = Paint.Style.FILL_AND_STROKE
            strokeWidth = 4f
            isAntiAlias = true
        }

        val width = width.toFloat()
        val height = height.toFloat()
        val radius = Math.min(width, height) * 0.12f

        // Draw controls (Editable positions)
        controlPositions.forEach { (name, pos) ->
            val cx = pos.first * width
            val cy = pos.second * height
            
            // Turtle colors
            when (name) {
                "WeakAttack" -> paint.color = 0xFF4CAF50 // Green
                "StrongAttack" -> paint.color = 0xFF8D6E63 // Brown
                "Jump" -> paint.color = 0xFFFF9800 // Orange
                "Shuriken" -> paint.color = 0xFF9C27B0 // Purple
                else -> paint.color = 0xFF757575 // Grey for triggers/select
            }

            canvas.drawCircle(cx, cy, radius, paint)
            
            // Draw label
            paint.color = 0xFFFFFFFF
            paint.textSize = radius * 0.4f
            canvas.drawText(name.substring(0, 1), cx - radius * 0.2f, cy + radius * 0.1f, paint)
        }
    }

    override fun onTouchEvent(event: MotionEvent): Boolean {
        val width = width.toFloat()
        val height = height.toFloat()
        val action = event.actionMasked

        if (action == MotionEvent.ACTION_DOWN || action == MotionEvent.ACTION_MOVE || action == MotionEvent.ACTION_UP) {
            val x = event.x
            val y = event.y
            
            // Check which control is touched (simplified hit detection)
            updateButtons(x, y, width, height)
            
            onControlChangedListener?.invoke(buttons, axes, pov)
            invalidate() // Redraw
            return true
        }
        return super.onTouchEvent(event)
    }

    private fun updateButtons(x: Float, y: Float, width: Float, height: Float) {
        buttons = 0
        // Simple distance-based hit detection for demonstration
        controlPositions.forEach { (name, pos) ->
            val cx = pos.first * width
            val cy = pos.second * height
            val dist = sqrt((x - cx).pow(2) + (y - cy).pow(2))
            if (dist < width * 0.12f) {
                buttons = when (name) {
                    "WeakAttack" -> buttons or 0x01 // 1
                    "StrongAttack" -> buttons or 0x02 // 2
                    "Jump" -> buttons or 0x04 // 3
                    "Shuriken" -> buttons or 0x08 // 4
                    "Dash" -> buttons or 0x10 // 5
                    "Select" -> buttons or 0x20 // 6
                    "AirJuggling" -> buttons or 0x40 // 7
                    "Special" -> buttons or 0x80 // 8
                    else -> buttons
                }
            }
        }
        
        // Axes (Left stick simulation)
        axes[0] = ((x / width) - 0.5f * 2000).toInt() // X axis
        axes[1] = ((y / height) - 0.5f * 2000).toInt() // Y axis
    }
}
=======
>>>>>>> origin/arena/bbae8122-tmnt-2003-psvita-port-androidf
