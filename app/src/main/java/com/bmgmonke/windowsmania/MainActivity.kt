package com.bmgmonke.windowsmania

import android.app.Activity
import android.content.Intent
import android.net.Uri
import android.os.Bundle
import android.provider.Settings
import android.view.Gravity
import android.widget.Button
import android.widget.LinearLayout
import android.widget.TextView
import android.widget.Toast
import java.io.File

class MainActivity : Activity() {
    private lateinit var status: TextView
    private lateinit var startButton: Button
    private var importedData: File? = null

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        importedData = File(filesDir, "Data.rsdk").takeIf { it.isFile && it.length() > 0L }

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setPadding(28, 32, 28, 32)
        }
        val title = TextView(this).apply {
            text = "WINDOWS MANIA"
            textSize = 28f
            gravity = Gravity.CENTER
        }
        status = TextView(this).apply {
            textSize = 15f
            gravity = Gravity.CENTER
            setPadding(0, 20, 0, 20)
        }
        val importButton = Button(this).apply {
            text = "IMPORT Data.rsdk"
            setOnClickListener {
                val picker = Intent(Intent.ACTION_OPEN_DOCUMENT).apply {
                    addCategory(Intent.CATEGORY_OPENABLE)
                    type = "*/*"
                }
                startActivityForResult(picker, REQUEST_DATA)
            }
        }
        val permissionButton = Button(this).apply {
            text = "ALLOW DISPLAY OVER OTHER APPS"
            setOnClickListener {
                startActivity(Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,
                    Uri.parse("package:$packageName")))
            }
        }
        startButton = Button(this).apply {
            setOnClickListener {
                if (SonicOverlayService.sessionActive) {
                    stopService(Intent(this@MainActivity, SonicOverlayService::class.java))
                    startButton.text = "START"
                    startButton.isEnabled = importedData?.isFile == true && Settings.canDrawOverlays(this@MainActivity)
                } else {
                    startSonicOverlay()
                }
            }
        }
        root.addView(title)
        root.addView(status)
        root.addView(importButton)
        root.addView(permissionButton)
        root.addView(startButton)
        setContentView(root)
        refreshStatus()
    }

    @Deprecated("Uses the platform activity result callback for broad Android compatibility")
    override fun onActivityResult(requestCode: Int, resultCode: Int, data: Intent?) {
        super.onActivityResult(requestCode, resultCode, data)
        if (requestCode != REQUEST_DATA || resultCode != RESULT_OK) return
        val uri = data?.data ?: return
        try {
            contentResolver.openInputStream(uri).use { input ->
                val stream = requireNotNull(input) { "Could not open the selected file" }
                val target = File(filesDir, "Data.rsdk")
                target.outputStream().use { output -> stream.copyTo(output) }
                require(target.length() > 0L) { "The selected file is empty" }
                importedData = target
                refreshStatus()
            }
        } catch (error: Exception) {
            Toast.makeText(this, "Import failed: ${error.message}", Toast.LENGTH_LONG).show()
        }
    }

    override fun onResume() {
        super.onResume()
        refreshStatus()
    }

    private fun refreshStatus() {
        val hasData = importedData?.isFile == true && (importedData?.length() ?: 0L) > 0L
        val allowed = Settings.canDrawOverlays(this)
        status.text = "Data.rsdk: ${if (hasData) "imported" else "not imported"}\nOverlay permission: ${if (allowed) "allowed" else "needed"}\n\nAndroid overlay prototype — game engine integration is not connected yet."
        val running = SonicOverlayService.sessionActive
        startButton.text = if (running) "GAME OVER" else "START"
        startButton.isEnabled = running || (hasData && allowed)
    }

    private fun startSonicOverlay() {
        if (!Settings.canDrawOverlays(this)) {
            startActivity(Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,
                Uri.parse("package:$packageName")))
            return
        }
        val service = Intent(this, SonicOverlayService::class.java)
        startForegroundService(service)
        startButton.text = "GAME OVER"
        startButton.isEnabled = true
        Toast.makeText(this, "Overlay session started", Toast.LENGTH_SHORT).show()
    }

    companion object { private const val REQUEST_DATA = 41 }
}
