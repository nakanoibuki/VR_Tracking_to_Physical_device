using UnityEngine;
using System.IO.Ports;

public class SerialManager : MonoBehaviour
{
    [Header("Target Head")]
    public Transform targetHead;

    [Header("Target Left Arm")]
    public Transform targetLeftArm;

    [Header("Target Right Arm")]
    public Transform targetRightArm;

    [Header("Serial Communication")]
    public string portName = "COM3"; //　実際のポート名で設定
    public int baudRate = 115200;

    [Header("State Control Keys")]
    public KeyCode trackKey = KeyCode.T;      // 追従モードへの切り替えキー
    public KeyCode fixKey = KeyCode.F;        // 固定モードへの切り替えキー
    public KeyCode quitKey = KeyCode.Escape;  // 終了キー

    // 状態定義
    private enum State
    {
        Active = 0, // 追従
        Fixed = 1,  // 固定
        Quit = 2    // 終了
    }
    private State currentState = State.Active;

    private SerialPort stream;
    private float targetHeadAngle = 90;
    private float targetLeftArmAngle = 90;
    private float targetRightArmAngle = 90;

    private float targetHeadAngleOffset = 0;
    private float targetLeftArmAngleOffset = 0;
    private float targetRightArmAngleOffset = 0;

    private const float stableAngle = 90f; // 固定状態の角度
    void Start()
    {
        currentState = State.Active;
        stream = new SerialPort(portName, baudRate);
        stream.NewLine = "\n";
        stream.Open();
    }

    void Update()
    {
        if (Input.GetKeyDown(quitKey)) QuitApplication();

        if (Input.GetKeyDown(trackKey))
        {
            currentState = State.Active;
            Debug.Log("状態遷移: 【追従 (Active)】");
        }
        if (Input.GetKeyDown(fixKey))
        {
            currentState = State.Fixed;
            Debug.Log("状態遷移: 【固定 (Fixed)】");
        }

        switch (currentState)
        {
            case State.Active: // 【追従状態】

                Vector3 rot = targetHead.eulerAngles;
                targetHeadAngle = rot.z;
                while (targetHeadAngle > 180f) targetHeadAngle -= 360f;
                while (targetHeadAngle < -180f) targetHeadAngle += 360f;

                rot = targetLeftArm.eulerAngles;
                targetLeftArmAngle = rot.z;
                while (targetLeftArmAngle > 180f) targetLeftArmAngle -= 360f;
                while (targetLeftArmAngle < -180f) targetLeftArmAngle += 360f;

                rot = targetRightArm.eulerAngles;
                targetRightArmAngle = rot.z;
                while (targetRightArmAngle > 180f) targetRightArmAngle -= 360f;
                while (targetRightArmAngle < -180f) targetRightArmAngle += 360f;

                if(Input.GetKeyDown(KeyCode.X) || OVRInput.GetDown(OVRInput.RawButton.X))
                {
                    targetHeadAngleOffset = targetHeadAngle;
                    targetLeftArmAngleOffset = targetLeftArmAngle;
                    targetRightArmAngleOffset = targetRightArmAngle;
                    Debug.Log("オフセットを設定しました。");
                }

                
                targetHeadAngle -= targetHeadAngleOffset;
                targetHeadAngle *= -1;
                targetHeadAngle += stableAngle;

                if(targetHeadAngle > 179f) targetHeadAngle = 179f;
                if(targetHeadAngle < 1f) targetHeadAngle = 1f;

                targetLeftArmAngle -= targetLeftArmAngleOffset;
                targetLeftArmAngle *= -1;
                targetLeftArmAngle += stableAngle;

                if(targetLeftArmAngle > 179f) targetLeftArmAngle = 179f;
                if(targetLeftArmAngle < 1f) targetLeftArmAngle = 1f;

                targetRightArmAngle -= targetRightArmAngleOffset;
                targetRightArmAngle *= -1;
                targetRightArmAngle += stableAngle;

                if(targetRightArmAngle > 179f) targetRightArmAngle = 179f;
                if(targetRightArmAngle < 1f) targetRightArmAngle = 1f;

                break;

            case State.Fixed: // 【固定状態】
                break;
        }

        stream.WriteLine(((int)currentState).ToString() + "," + targetHeadAngle.ToString("F2") + "," + targetLeftArmAngle.ToString("F2") + "," + targetRightArmAngle.ToString("F2"));
    }


    void QuitApplication()
    {
        stream.WriteLine(((int)State.Quit).ToString() + "," + targetHeadAngle.ToString("F2") + "," + targetLeftArmAngle.ToString("F2") + "," + targetRightArmAngle.ToString("F2"));

#if UNITY_EDITOR
        UnityEditor.EditorApplication.isPlaying = false;
#else
        Application.Quit();
#endif
    }

    // 終了時に自動で呼ばれ、シリアルポートを安全に閉じる
    void OnDestroy()
    {
        stream.Close();
        Debug.Log("シリアルポートを閉じました。");
    }
}