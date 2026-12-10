package com.bmgmonke.windowsmania

import android.app.Notification
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.Service
import android.content.Intent
import android.graphics.Canvas
import android.graphics.Color
import android.graphics.Paint
import android.graphics.Path
import android.graphics.PixelFormat
import android.graphics.RectF
import android.os.Build
import android.os.IBinder
import android.provider.Settings
import android.view.Gravity
import android.view.MotionEvent
import android.view.View
import android.view.WindowManager
import android.widget.Button
import android.widget.LinearLayout
import android.widget.TextView

class SonicOverlayService : Service() {
    private lateinit var windowManager: WindowManager
    private var overlay: LinearLayout? = null

    override fun onCreate() {
        super.onCreate()
        sessionActive = true
        createNotificationChannel()
        startForeground(NOTIFICATION_ID, buildNotification())
        if (Settings.canDrawOverlays(this)) showOverlay() else stopSelf()
    }

    @Suppress("DEPRECATION")
    private fun showOverlay() {
        windowManager = getSystemService(WINDOW_SERVICE) as WindowManager
        val panel = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setPadding(14, 12, 14, 12)
            setBackgroundColor(Color.rgb(22, 35, 64))
        }
        val heading = TextView(this).apply {
            text = "SONIC SESSION"
            textSize = 18f
            setTextColor(Color.WHITE)
            gravity = Gravity.CENTER
        }
        val note = TextView(this).apply {
            text = "Sonic Mania engine is not connected"
            textSize = 12f
            setTextColor(Color.LTGRAY)
            gravity = Gravity.CENTER
            setPadding(0, 6, 0, 10)
        }

        val dpad = LinearLayout(this).apply { gravity = Gravity.CENTER }
        val left = controlButton("◀", GAMEPAD_LEFT)
        val up = controlButton("▲", GAMEPAD_UP)
        val down = controlButton("▼", GAMEPAD_DOWN)
        val right = controlButton("▶", GAMEPAD_RIGHT)
        val vertical = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
        }
        vertical.addView(up)
        vertical.addView(down)
        dpad.addView(left)
        dpad.addView(vertical)
        dpad.addView(right)

        val actionRow = LinearLayout(this).apply { gravity = Gravity.CENTER }
        actionRow.addView(controlButton("B", GAMEPAD_B))
        actionRow.addView(controlButton("A  JUMP", GAMEPAD_A))

        val gameOver = Button(this).apply {
            text = "GAME OVER"
            setOnClickListener { stopSession() }
        }
        panel.addView(heading)
        panel.addView(note)
        panel.addView(dpad)
        panel.addView(actionRow)
        panel.addView(gameOver)

        val type = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O)
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY
        else WindowManager.LayoutParams.TYPE_PHONE
        val params = WindowManager.LayoutParams(
            dp(280),
            WindowManager.LayoutParams.WRAP_CONTENT,
            type,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
            PixelFormat.TRANSLUCENT
        ).apply {
            gravity = Gravity.TOP or Gravity.CENTER_HORIZONTAL
            y = 50
        }
        windowManager.addView(panel, params)
        overlay = panel
    }

    private fun dp(value: Int): Int = (value * resources.displayMetrics.density).toInt()

    private fun controlButton(label: String, key: String): Button {
        return Button(this).apply {
            text = label
            setOnTouchListener { view, event ->
                when (event.actionMasked) {
                    MotionEvent.ACTION_DOWN -> {
                        sendGamepadEvent(key, true)
                        view.isPressed = true
                        true
                    }
                    MotionEvent.ACTION_UP, MotionEvent.ACTION_CANCEL -> {
                        sendGamepadEvent(key, false)
                        view.isPressed = false
                        true
                    }
                    else -> true
                }
            }
        }
    }

    private fun sendGamepadEvent(key: String, pressed: Boolean) {
        sendBroadcast(Intent(ACTION_GAMEPAD_INPUT).apply {
            setPackage(packageName)
            putExtra(EXTRA_KEY, key)
            putExtra(EXTRA_PRESSED, pressed)
        })
    }

    private fun stopSession() {
        sessionActive = false
        overlay?.let { runCatching { windowManager.removeView(it) } }
        overlay = null
        stopForeground(STOP_FOREGROUND_REMOVE)
        stopSelf()
    }

    private fun createNotificationChannel() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            val channel = NotificationChannel(CHANNEL_ID, "Sonic overlay", NotificationManager.IMPORTANCE_LOW)
            getSystemService(NotificationManager::class.java).createNotificationChannel(channel)
        }
    }

    private fun buildNotification(): Notification {
        val builder = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O)
            Notification.Builder(this, CHANNEL_ID) else Notification.Builder(this)
        return builder.setContentTitle("Windows Mania")
            .setContentText("Sonic overlay session is active")
            .setSmallIcon(android.R.drawable.ic_media_play)
            .setOngoing(true)
            .build()
    }

    override fun onDestroy() {
        sessionActive = false
        overlay?.let { runCatching { windowManager.removeView(it) } }
        overlay = null
        super.onDestroy()
    }

    override fun onBind(intent: Intent?): IBinder? = null

    companion object {
        @Volatile var sessionActive: Boolean = false
            private set
        const val ACTION_GAMEPAD_INPUT = "com.bmgmonke.windowsmania.GAMEPAD_INPUT"
        const val EXTRA_KEY = "key"
        const val EXTRA_PRESSED = "pressed"
        const val GAMEPAD_LEFT = "left"
        const val GAMEPAD_RIGHT = "right"
        const val GAMEPAD_UP = "up"
        const val GAMEPAD_DOWN = "down"
        const val GAMEPAD_A = "a"
        const val GAMEPAD_B = "b"
        private const val CHANNEL_ID = "sonic_overlay"
        private const val NOTIFICATION_ID = 7
    }
}
