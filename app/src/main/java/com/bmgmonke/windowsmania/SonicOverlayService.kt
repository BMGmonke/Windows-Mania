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
        val sonic = SonicSpriteView(this).apply {
            contentDescription = "Sonic the Hedgehog"
        }
        val note = TextView(this).apply {
            text = "SONIC IS HERE"
            textSize = 12f
            setTextColor(Color.rgb(120, 205, 255))
            gravity = Gravity.CENTER
            setPadding(0, 2, 0, 8)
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
        panel.addView(sonic, LinearLayout.LayoutParams(180, 190))
        panel.addView(note)
        panel.addView(dpad)
        panel.addView(actionRow)
        panel.addView(gameOver)

        val type = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O)
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY
        else WindowManager.LayoutParams.TYPE_PHONE
        val params = WindowManager.LayoutParams(
            WindowManager.LayoutParams.WRAP_CONTENT,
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

    private class SonicSpriteView(context: android.content.Context) : View(context) {
        private val paint = Paint(Paint.ANTI_ALIAS_FLAG)
        private fun color(value: Int) { paint.color = value; paint.style = Paint.Style.FILL }
        private fun oval(c: Canvas, x: Float, y: Float, rx: Float, ry: Float, value: Int) {
            color(value); c.drawOval(RectF(x-rx, y-ry, x+rx, y+ry), paint)
        }
        override fun onDraw(canvas: Canvas) {
            super.onDraw(canvas)
            val sx = width / 180f
            val sy = height / 190f
            canvas.save()
            canvas.scale(sx, sy)
            val blue = Color.rgb(0, 105, 220)
            val darkBlue = Color.rgb(0, 55, 145)
            val cream = Color.rgb(255, 220, 165)
            val red = Color.rgb(220, 28, 42)
            val white = Color.WHITE
            // Back spikes and quills
            val spikes = Path().apply {
                moveTo(72f, 72f); lineTo(18f, 35f); lineTo(48f, 82f)
                lineTo(12f, 91f); lineTo(57f, 105f); lineTo(34f, 139f)
                lineTo(88f, 124f); lineTo(132f, 142f); lineTo(147f, 94f)
                close()
            }
            color(blue); canvas.drawPath(spikes, paint)
            // Shoes and legs
            oval(canvas, 75f, 145f, 10f, 22f, cream)
            oval(canvas, 111f, 145f, 10f, 22f, cream)
            oval(canvas, 68f, 165f, 28f, 13f, red)
            oval(canvas, 119f, 165f, 29f, 13f, red)
            color(white); canvas.drawRoundRect(RectF(49f,158f,86f,166f),4f,4f,paint)
            canvas.drawRoundRect(RectF(101f,158f,137f,166f),4f,4f,paint)
            // Body, arms and gloves
            oval(canvas, 94f, 119f, 27f, 34f, blue)
            oval(canvas, 55f, 119f, 12f, 25f, cream)
            oval(canvas, 134f, 119f, 12f, 25f, cream)
            oval(canvas, 48f, 139f, 13f, 10f, white)
            oval(canvas, 142f, 139f, 13f, 10f, white)
            oval(canvas, 95f, 131f, 18f, 21f, cream)
            // Head and muzzle
            oval(canvas, 94f, 78f, 48f, 49f, blue)
            oval(canvas, 110f, 101f, 27f, 19f, cream)
            // Tall eyes
            oval(canvas, 94f, 67f, 17f, 29f, white)
            oval(canvas, 111f, 68f, 13f, 25f, white)
            oval(canvas, 102f, 76f, 5f, 15f, Color.rgb(0, 130, 210))
            oval(canvas, 116f, 76f, 5f, 14f, Color.rgb(0, 130, 210))
            oval(canvas, 103f, 78f, 2.5f, 9f, Color.BLACK)
            oval(canvas, 117f, 78f, 2.5f, 9f, Color.BLACK)
            oval(canvas, 129f, 96f, 5f, 4f, Color.BLACK)
            color(Color.rgb(80, 35, 25)); paint.style = Paint.Style.STROKE; paint.strokeWidth = 2.5f
            canvas.drawArc(RectF(101f,96f,130f,116f), 15f, 115f, false, paint)
            paint.style = Paint.Style.FILL
            // Ear
            val ear = Path().apply { moveTo(58f,54f); lineTo(63f,17f); lineTo(91f,49f); close() }
            color(blue); canvas.drawPath(ear, paint)
            val innerEar = Path().apply { moveTo(66f,46f); lineTo(68f,28f); lineTo(82f,47f); close() }
            color(cream); canvas.drawPath(innerEar, paint)
            // Forehead quiff
            val quiff = Path().apply {
                moveTo(65f,58f); lineTo(47f,28f); lineTo(82f,43f)
                lineTo(94f,24f); lineTo(104f,51f); close()
            }
            color(blue); canvas.drawPath(quiff, paint)
            canvas.restore()
        }
    }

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
