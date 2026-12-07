package com.example.elevatordisplay;

import android.graphics.Color;
import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;
import android.widget.Toast;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity implements View.OnClickListener, Network.ElevatorEventListener{
    private TextView cardDisplay, tvDirection, tvStatus;
    private Button btn1, btn2, btn3;
    private Network network;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        cardDisplay = findViewById(R.id.tvDisplay);
        tvDirection = findViewById(R.id.tvDirection);
        tvStatus = findViewById(R.id.tvStatus);

        btn1 = findViewById(R.id.btn1);
        btn2 = findViewById(R.id.btn2);
        btn3 = findViewById(R.id.btn3);

        btn1.setOnClickListener(this);
        btn2.setOnClickListener(this);
        btn3.setOnClickListener(this);

        network = new Network(this);
        network.connect();
    }

    @Override
    public void onClick(View v){
        int id = v.getId();

        if (id == R.id.btn1){
            network.requestFloor("1");
        } else if (id == R.id.btn2) {
            network.requestFloor("2");
        } else if (id == R.id.btn3){
            network.requestFloor("3");
        }

    }

    @Override
    public void onFloorReceived(String payload){
        runOnUiThread(() -> {
            String[] parts = payload.trim().split(":");
            String floor = parts[0];
            String direction = (parts.length > 1) ? parts[1] : "IDLE";

            cardDisplay.setText(floor);

            switch(direction){
                case "UP":
                    tvDirection.setText("▲");
                    tvDirection.setTextColor(Color.parseColor("#4CAF50"));
                    tvDirection.setVisibility(View.VISIBLE);
                    tvStatus.setText("GOING UP");
                    setButtonsEnabled(false);
                    break;

                case "DOWN":
                    tvDirection.setText("▼");
                    tvDirection.setTextColor(Color.parseColor("#FFC107"));
                    tvDirection.setVisibility(View.VISIBLE);
                    tvStatus.setText("GOING DOWN");
                    setButtonsEnabled(false);
                    break;

                case "ERROR":
                    tvDirection.setText("!");
                    tvDirection.setTextColor(Color.parseColor("#F44336"));
                    tvDirection.setVisibility(View.VISIBLE);
                    tvStatus.setText("ERROR");
                    setButtonsEnabled(true);
                    break;

                default:
                    tvDirection.setVisibility(View.INVISIBLE);
                    tvStatus.setText("IDLE");
                    setButtonsEnabled(true);
                    break;
            }
        });
    }

    private void setButtonsEnabled(boolean enabled){
        btn1.setEnabled(enabled);
        btn2.setEnabled(enabled);
        btn3.setEnabled(enabled);
        float alpha = enabled ? 1.0f : 0.5f;
        btn1.setAlpha(alpha);
        btn2.setAlpha(alpha);
        btn3.setAlpha(alpha);
    }
    @Override
    public void onConnectionStatusChanged(boolean isConnected){
        runOnUiThread(() -> {
            String message = isConnected ? "Connected to the elevator!" : "Fail in the MQTT connection!";
            Toast.makeText(this, message, Toast.LENGTH_SHORT).show();
        });
    }

    @Override
    protected void onDestroy(){
        super.onDestroy();
        if (network != null){
            network.disconnect();
        }
    }
}