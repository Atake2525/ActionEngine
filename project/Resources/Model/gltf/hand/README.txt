一人称用の両手モデル / ActionEngine — 確認済み最終出力

元モデル: Resources/Model/gltf/char/idle.gltf
45ボーン、2メッシュ、24,608三角形、30fps。
参考写真に合わせ、指は手のひら側へ自然に曲げ、親指は人差し指側に開いた形です。
Blenderで手動調整した左右の前腕角度を全6アニメーションに反映しています。
その角度のまま画面内に収まるよう、左手を約9.76cm、右手を約9.35cm上げています。

アニメーション（各glTFには対応する1アニメーションだけを収録）
  hand_idle.gltf    待機       2.00秒、ループ
  hand_walk.gltf    歩行       1.00秒、ループ
  hand_run.gltf     走行       約0.733秒、ループ
  hand_crouch.gltf  しゃがみ移動 1.60秒、ループ
  hand_jump.gltf    ジャンプ    0.80秒、単発
  hand_fall.gltf    落下       1.00秒、ループ

待機の上下動
  上下振幅 ±2cm、合計移動幅4cm、2秒周期。
  奥行きの揺れは ±1mm。
  FPS_RootのローカルYがBlenderの上下方向です。
  glTFでは+Y、ActionEngineでも+Yが上下方向です。
  ループの開始・終了姿勢は一致しています。

同じフォルダに必要なファイル
  各glTFと同名の.bin
  hand_surface.png / hand_joints.png
これらの相対参照は同じフォルダに置くことを前提としています。

カメラ
  通常: 垂直FOV 1.2 rad（約68.75度）
  走行: 垂直FOV 1.4 rad（約80.21度）
  画面比率16:9、near 0.1、単位m。
  Blenderは-Y前方/+Z上、出力glTFは+Z前方/+Y上。
  ActionEngineのModelLoaderによるX反転を前提としています。

ゲームで使う場合
  手モデルの親行列にカメラのワールド行列を設定します。
  モデルのTransformは位置・回転0、スケール1で使います。
  モデルに目の高さやプレイヤー位置を二重に加算しないでください。
  hand_idle.gltfをisAnimation=trueで読み込み、ほかのクリップを
  Model::AddAnimationで同じモデルに追加できます。
  全ファイルでボーン名・ノード順・メッシュ構成は同一です。
  キャッシュキーが本体のidle.gltfなどと重複しないようhand_を付けています。
  クリップ名は拡張子を除いたファイル名です。
  glTF extrasのloopは説明用です。実際のループ設定は再生側で行います。

編集用データ
  fps_hands.blend: 最新の手の形・角度・上下動を含む6アクション。
  FPS_Hands_Previewが一人称カメラ用シーンです。
  Hand_Pose_Reference_Reviewは片手の正面・横を確認するためのシーンです。
  ゲーム用glTFにはFPS_Hands_EXPORTのリグと2メッシュだけを出力しています。
  確認用カメラ、ライト、片手コピー、過去のバックアップアクションは含めていません。

検証
  validation.json: ウェイト、逆バインド行列、UV・法線・接線、参照ファイル、
  クリップ構成、再生時間、ループ継ぎ目の検証結果。
  animation_validation.json: 全6glTFをBlenderへ再読み込みし、元のリグと
  開始・中間・終了などの関節位置を照合した結果。待機の上下幅4cmも確認。
  この出力ではゲーム側の読み込み・描画コードは変更していません。

作業方針: 今後の調整は指示があるまでBlender内のみ。再エクスポートは明示された時だけ。
